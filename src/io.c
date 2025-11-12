// io.c - I/O operations (storage and reporting)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>
#include <time.h>
#ifdef _WIN32
#include <direct.h>
#define mkdir(path, mode) _mkdir(path)
#endif
#include "../include/io.h"
#include "../include/common.h"

/* ============================================ */
/*           STORAGE IMPLEMENTATION             */
/* ============================================ */

static char *output_directory = NULL;
static int file_counter = 0;

int init_storage(const char *output_dir) {
    printf("[STORAGE] Initializing storage system...\n");
    printf("[STORAGE] Output directory: %s\n", output_dir ? output_dir : "./data/pages");
    
    const char *dir = output_dir ? output_dir : "./data/pages";
    
    struct stat st = {0};
    if (stat(dir, &st) == -1) {
        printf("[STORAGE] Creating directory: %s\n", dir);
        
        char parent_dir[512];
        strncpy(parent_dir, dir, sizeof(parent_dir) - 1);
        parent_dir[sizeof(parent_dir) - 1] = '\0';
        
        char *last_slash = strrchr(parent_dir, '/');
        if (!last_slash) {
            last_slash = strrchr(parent_dir, '\\');
        }
        
        if (last_slash) {
            *last_slash = '\0';
            if (stat(parent_dir, &st) == -1) {
                mkdir(parent_dir, 0755);
            }
        }
        
        if (mkdir(dir, 0755) != 0 && errno != EEXIST) {
            fprintf(stderr, "Error: Failed to create directory %s: %s\n", dir, strerror(errno));
            return -1;
        }
    }
    
    output_directory = str_duplicate(dir);
    if (!output_directory) {
        fprintf(stderr, "Error: Failed to duplicate output directory string\n");
        return -1;
    }
    
    file_counter = 0;
    printf("[STORAGE] Storage system initialized successfully\n");
    return 0;
}

int store_content(const char *url, const char *content, size_t size) {
    printf("[STORAGE] Storing page: %s (%zu bytes)\n", url, size);
    
    if (!output_directory) {
        fprintf(stderr, "Error: Storage not initialized\n");
        return -1;
    }
    
    /* Generate filename */
    char filename[1024];
    char *safe_name = url_to_filename(url);
    if (safe_name) {
        snprintf(filename, sizeof(filename), "%s/%s", output_directory, safe_name);
        free(safe_name);
    } else {
        /* Fallback to numbered files */
        snprintf(filename, sizeof(filename), "%s/page_%04d.html", output_directory, file_counter++);
    }
    
    /* Write to file */
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Error: Failed to open file %s for writing: %s\n", filename, strerror(errno));
        return -1;
    }
    
    size_t written = fwrite(content, 1, size, fp);
    fclose(fp);
    
    if (written != size) {
        fprintf(stderr, "Error: Failed to write complete content to file\n");
        return -1;
    }
    
    printf("[STORAGE] Successfully stored to: %s\n", filename);
    return 0;
}

void cleanup_storage(void) {
    printf("[STORAGE] Cleaning up storage system...\n");
    
    if (output_directory) {
        free(output_directory);
        output_directory = NULL;
    }
    
    printf("[STORAGE] Storage system cleaned up\n");
}

/* ============================================ */
/*           REPORTING IMPLEMENTATION           */
/* ============================================ */

static CrawlStats stats = {0};

int init_stats(const char *seed_url) {
    memset(&stats, 0, sizeof(CrawlStats));
    stats.seed_url = str_duplicate(seed_url);
    stats.start_time = time(NULL);
    return 0;
}

void stats_page_crawled(size_t bytes) {
    stats.pages_crawled++;
    stats.bytes_downloaded += bytes;
}

void stats_page_failed(void) {
    stats.pages_failed++;
}

void stats_links_extracted(int count) {
    stats.links_extracted += count;
}

void stats_links_filtered(int count) {
    stats.links_filtered += count;
}

CrawlStats* get_stats(void) {
    return &stats;
}

void print_progress(void) {
    double mb = stats.bytes_downloaded / (1024.0 * 1024.0);
    printf("  [PROGRESS] Pages: %d | Failed: %d | Links: %d | Downloaded: %.2f MB\n",
           stats.pages_crawled, stats.pages_failed, stats.links_extracted, mb);
}

static void format_duration(time_t seconds, char *buffer, size_t size) {
    int hours = seconds / 3600;
    int minutes = (seconds % 3600) / 60;
    int secs = seconds % 60;
    
    if (hours > 0) {
        snprintf(buffer, size, "%dh %dm %ds", hours, minutes, secs);
    } else if (minutes > 0) {
        snprintf(buffer, size, "%dm %ds", minutes, secs);
    } else {
        snprintf(buffer, size, "%ds", secs);
    }
}

void print_summary(void) {
    stats.end_time = time(NULL);
    time_t duration = stats.end_time - stats.start_time;
    char duration_str[64];
    format_duration(duration, duration_str, sizeof(duration_str));
    
    double mb = stats.bytes_downloaded / (1024.0 * 1024.0);
    double pages_per_sec = duration > 0 ? (double)stats.pages_crawled / duration : 0;
    
    printf("\n");
    printf("================================================================\n");
    printf("                    CRAWL SUMMARY REPORT                    \n");
    printf("================================================================\n");
    printf("  Seed URL        : %-43s\n", stats.seed_url ? stats.seed_url : "N/A");
    printf("  Duration        : %-43s\n", duration_str);
    printf("----------------------------------------------------------------\n");
    printf("  Pages Crawled   : %-43d\n", stats.pages_crawled);
    printf("  Pages Failed    : %-43d\n", stats.pages_failed);
    printf("  Success Rate    : %.2f%%\n", 
           stats.pages_crawled + stats.pages_failed > 0 ? 
           (100.0 * stats.pages_crawled) / (stats.pages_crawled + stats.pages_failed) : 0);
    printf("----------------------------------------------------------------\n");
    printf("  Links Extracted : %-43d\n", stats.links_extracted);
    printf("  Links Filtered  : %-43d\n", stats.links_filtered);
    printf("  Unique Links    : %-43d\n", stats.links_extracted - stats.links_filtered);
    printf("----------------------------------------------------------------\n");
    printf("  Data Downloaded : %.2f MB\n", mb);
    printf("  Avg Page Size   : %.2f KB\n", 
           stats.pages_crawled > 0 ? (stats.bytes_downloaded / 1024.0) / stats.pages_crawled : 0);
    printf("  Crawl Speed     : %.2f pages/sec\n", pages_per_sec);
    printf("================================================================\n");
    printf("\n");
}

int save_summary_report(const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        fprintf(stderr, "Error: Failed to open report file: %s\n", filename);
        return -1;
    }
    
    stats.end_time = time(NULL);
    time_t duration = stats.end_time - stats.start_time;
    char duration_str[64];
    format_duration(duration, duration_str, sizeof(duration_str));
    
    double mb = stats.bytes_downloaded / (1024.0 * 1024.0);
    double pages_per_sec = duration > 0 ? (double)stats.pages_crawled / duration : 0;
    
    fprintf(fp, "================================================================================\n");
    fprintf(fp, "                         WEB CRAWLER SUMMARY REPORT\n");
    fprintf(fp, "================================================================================\n\n");
    
    fprintf(fp, "CRAWL INFORMATION\n");
    fprintf(fp, "--------------------------------------------------------------------------------\n");
    fprintf(fp, "  Seed URL          : %s\n", stats.seed_url ? stats.seed_url : "N/A");
    fprintf(fp, "  Start Time        : %s", ctime(&stats.start_time));
    fprintf(fp, "  End Time          : %s", ctime(&stats.end_time));
    fprintf(fp, "  Duration          : %s\n\n", duration_str);
    
    fprintf(fp, "CRAWL STATISTICS\n");
    fprintf(fp, "--------------------------------------------------------------------------------\n");
    fprintf(fp, "  Pages Crawled     : %d\n", stats.pages_crawled);
    fprintf(fp, "  Pages Failed      : %d\n", stats.pages_failed);
    fprintf(fp, "  Success Rate      : %.2f%%\n", 
            stats.pages_crawled + stats.pages_failed > 0 ? 
            (100.0 * stats.pages_crawled) / (stats.pages_crawled + stats.pages_failed) : 0);
    fprintf(fp, "  Links Extracted   : %d\n", stats.links_extracted);
    fprintf(fp, "  Links Filtered    : %d\n", stats.links_filtered);
    fprintf(fp, "  Unique Links      : %d\n\n", stats.links_extracted - stats.links_filtered);
    
    fprintf(fp, "DATA TRANSFER\n");
    fprintf(fp, "--------------------------------------------------------------------------------\n");
    fprintf(fp, "  Total Downloaded  : %.2f MB\n", mb);
    fprintf(fp, "  Avg Page Size     : %.2f KB\n", 
            stats.pages_crawled > 0 ? (stats.bytes_downloaded / 1024.0) / stats.pages_crawled : 0);
    fprintf(fp, "  Crawl Speed       : %.2f pages/sec\n\n", pages_per_sec);
    
    fprintf(fp, "================================================================================\n");
    fprintf(fp, "                            END OF REPORT\n");
    fprintf(fp, "================================================================================\n");
    
    fclose(fp);
    printf("[REPORT] Summary saved to: %s\n", filename);
    return 0;
}

void cleanup_stats(void) {
    if (stats.seed_url) {
        free(stats.seed_url);
        stats.seed_url = NULL;
    }
}
