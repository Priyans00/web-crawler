// main.c - Web crawler entry point

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
    #include <windows.h>
    #define sleep_ms(ms) Sleep(ms)
#else
    #include <unistd.h>
    #define sleep_ms(ms) usleep((ms) * 1000)
#endif

#include "../include/crawler.h"
#include "../include/fetch.h"
#include "../include/parse.h"
#include "../include/frontier.h"
#include "../include/visited.h"
#include "../include/storage.h"
#include "../include/linkgraph.h"
#include "../include/utils.h"
#include "../include/report.h"

CrawlSettings* create_default_settings(void) {
    CrawlSettings *settings = (CrawlSettings *)malloc(sizeof(CrawlSettings));
    if (!settings) {
        fprintf(stderr, "Error: Failed to allocate CrawlSettings\n");
        return NULL;
    }
    
    settings->max_depth = DEFAULT_MAX_DEPTH;
    settings->max_pages = DEFAULT_MAX_PAGES;
    settings->delay_ms = 1000;
    settings->respect_robots = true;
    settings->user_agent = str_duplicate("WebCrawler/1.0 (Educational)");
    settings->output_dir = str_duplicate("./data/pages");
    
    return settings;
}

/**
 * Free crawler settings
 */
void free_settings(CrawlSettings *settings) {
    if (settings) {
        if (settings->user_agent) free(settings->user_agent);
        if (settings->output_dir) free(settings->output_dir);
        free(settings);
    }
}

/**
 * Initialize crawler with given settings
 */
int initialize_crawler(CrawlSettings *settings) {
    printf("\n");
    printf("================================================================\n");
    printf("               INITIALIZING WEB CRAWLER                     \n");
    printf("================================================================\n");
    printf("  Max Depth       : %-43d\n", settings->max_depth);
    printf("  Max Pages       : %-43d\n", settings->max_pages);
    printf("  Request Delay   : %-40d ms\n", settings->delay_ms);
    printf("  User Agent      : %-43s\n", settings->user_agent ? settings->user_agent : "N/A");
    printf("  Output Dir      : %-43s\n", settings->output_dir);
    printf("================================================================\n");
    printf("\n");
    
    if (init_fetch() != 0) {
        fprintf(stderr, "Failed to initialize fetch module\n");
        return -1;
    }
    
    if (init_parser() != 0) {
        fprintf(stderr, "Failed to initialize parser module\n");
        return -1;
    }
    
    if (init_frontier() != 0) {
        fprintf(stderr, "Failed to initialize frontier\n");
        return -1;
    }
    
    if (init_visited() != 0) {
        fprintf(stderr, "Failed to initialize visited set\n");
        return -1;
    }
    
    if (init_storage(settings->output_dir) != 0) {
        fprintf(stderr, "Failed to initialize storage\n");
        return -1;
    }
    
    if (init_link_graph() != 0) {
        fprintf(stderr, "Failed to initialize link graph\n");
        return -1;
    }
    
    printf("\n[CRAWLER] All modules initialized successfully\n\n");
    return 0;
}

/**
 * Main crawl loop - orchestrates the crawling process
 */
void crawl(const char *seed_url, CrawlSettings *settings) {
    printf("\n");
    printf("================================================================\n");
    printf("                      STARTING CRAWL                        \n");
    printf("================================================================\n");
    printf("  Seed URL: %-55s\n", seed_url);
    printf("================================================================\n");
    printf("\n");
    
    init_stats(seed_url);
    
    int pages_crawled = 0;
    
    if (add_to_frontier(seed_url, 0) != 0) {
        fprintf(stderr, "Error: Failed to add seed URL to frontier\n");
        return;
    }
    
    while (!is_frontier_empty() && pages_crawled < settings->max_pages) {
        char current_url[MAX_URL_LENGTH];
        int depth;
        
        if (get_next_url(current_url, &depth) != 0) {
            break;
        }
        
        if (is_visited(current_url)) {
            printf("[CRAWLER] URL already visited, skipping: %s\n", current_url);
            continue;
        }
        
        if (depth > settings->max_depth) {
            printf("[CRAWLER] Max depth reached for: %s\n", current_url);
            continue;
        }
        
        mark_visited(current_url);
        
        printf("\n+----------------------------------------------------------------+\n");
        printf("| PAGE %3d/%3d | DEPTH: %d | Fetching...                        |\n", 
               pages_crawled + 1, settings->max_pages, depth);
        printf("+----------------------------------------------------------------+\n");
        printf("  URL: %s\n", current_url);
        
        PageData *page = fetch_page(current_url, settings->user_agent);
        if (!page) {
            fprintf(stderr, "  [ERROR] Failed to fetch page\n");
            stats_page_failed();
            continue;
        }
        
        if (page->status_code != 200) {
            printf("  [WARN] Non-200 status code (%d), skipping\n", page->status_code);
            stats_page_failed();
            free_page_data(page);
            continue;
        }
        
        printf("  [OK] Fetched %zu bytes (HTTP %d)\n", page->size, page->status_code);
        
        if (store_content(current_url, page->data, page->size) != 0) {
            fprintf(stderr, "  [ERROR] Failed to store page content\n");
        } else {
            printf("  [OK] Content saved\n");
        }
        
        LinkList *links = parse_page(page->data, current_url);
        if (links) {
            printf("  [OK] Extracted %d links\n", links->count);
            stats_links_extracted(links->count);
            
            update_link_graph(current_url, links->links, links->count);
            
            int added = 0;
            int filtered = 0;
            for (int i = 0; i < links->count; i++) {
                if (!is_visited(links->links[i]) && is_valid_url(links->links[i])) {
                    if (add_to_frontier(links->links[i], depth + 1) == 0) {
                        added++;
                    }
                } else {
                    filtered++;
                }
            }
            printf("  [OK] Added %d new URLs | Filtered %d duplicates\n", added, filtered);
            stats_links_filtered(filtered);
            
            free_link_list(links);
        }
        
        stats_page_crawled(page->size);
        
        free_page_data(page);
        pages_crawled++;
        
        print_progress();
        
        if (settings->delay_ms > 0 && !is_frontier_empty()) {
            printf("  [WAIT] Sleeping for %d ms (politeness delay)...\n", settings->delay_ms);
#ifdef _WIN32
            Sleep(settings->delay_ms);
#else
            usleep(settings->delay_ms * 1000);
#endif
        }
    }
    
    printf("\n");
    printf("================================================================\n");
    printf("                       CRAWL COMPLETED                      \n");
    printf("================================================================\n");
    printf("  Pages Crawled   : %-43d\n", pages_crawled);
    printf("  Total Visited   : %-43d\n", visited_count());
    printf("  Frontier Size   : %-43d\n", frontier_size());
    printf("  Link Graph      : %-40d edges\n", link_graph_size());
    printf("================================================================\n");
    
    /* Print detailed summary */
    print_summary();
}

/**
 * Cleanup and free all resources
 */
void cleanup(void) {
    printf("\n[CLEANUP] Cleaning up all modules...\n");
    
    cleanup_stats();
    cleanup_link_graph();
    cleanup_storage();
    cleanup_visited();
    cleanup_frontier();
    cleanup_parser();
    cleanup_fetch();
    
    printf("[CLEANUP] Cleanup complete\n");
}

/**
 * Main entry point
 */
int main(int argc, char *argv[]) {
    printf("\n");
    printf("========================================\n");
    printf("    Web Crawler v1.0                   \n");
    printf("    Educational Purpose Only           \n");
    printf("========================================\n");
    printf("\n");
    
    /* Get seed URL from command line or use default */
    const char *seed_url = "http://example.com";
    if (argc > 1) {
        seed_url = argv[1];
    } else {
        printf("Usage: %s <seed_url>\n", argv[0]);
        printf("Using default seed URL: %s\n\n", seed_url);
    }
    
    /* Create crawler settings */
    CrawlSettings *settings = create_default_settings();
    if (!settings) {
        fprintf(stderr, "Failed to create crawler settings\n");
        return 1;
    }
    
    if (initialize_crawler(settings) != 0) {
        fprintf(stderr, "Failed to initialize crawler\n");
        free_settings(settings);
        return 1;
    }
    
    /* Start crawling */
    crawl(seed_url, settings);
    
    /* Save outputs */
    printf("\n[OUTPUT] Saving results...\n");
    save_link_graph("./data/links/linkgraph.txt");
    save_summary_report("./data/links/summary_report.txt");
    printf("[OUTPUT] All results saved\n");
    
    /* Cleanup */
    cleanup();
    free_settings(settings);
    
    printf("\n");
    printf("================================================================\n");
    printf("                   CRAWLING SESSION ENDED                   \n");
    printf("================================================================\n");
    printf("  Pages stored in  : ./data/pages/                         \n");
    printf("  Link graph       : ./data/links/linkgraph.txt            \n");
    printf("  Summary report   : ./data/links/summary_report.txt       \n");
    printf("================================================================\n");
    printf("\n");
    
    return 0;
}
