// io.h - I/O operations (storage and reporting)

#ifndef IO_H
#define IO_H

#include <time.h>
#include <stdbool.h>
#include <stddef.h>

/* ============================================ */
/*           PAGE STORAGE                       */
/* ============================================ */

/**
 * Initialize the storage system
 * 
 * @param output_dir Directory to store downloaded pages
 * @return 0 on success, -1 on failure
 */
int init_storage(const char *output_dir);

/**
 * Store page content to disk
 * 
 * @param url The URL of the page (used for filename generation)
 * @param content The page content to store
 * @param size Size of the content in bytes
 * @return 0 on success, -1 on failure
 */
int store_content(const char *url, const char *content, size_t size);

/**
 * Cleanup storage system
 */
void cleanup_storage(void);

/* ============================================ */
/*           CRAWL STATISTICS & REPORTING       */
/* ============================================ */

/**
 * Crawl statistics structure
 */
typedef struct {
    int pages_crawled;
    int pages_failed;
    int links_extracted;
    int links_filtered;
    int bytes_downloaded;
    time_t start_time;
    time_t end_time;
    char *seed_url;
} CrawlStats;

/**
 * Initialize statistics tracking
 * 
 * @param seed_url The initial URL being crawled
 * @return 0 on success, -1 on failure
 */
int init_stats(const char *seed_url);

/**
 * Record a successful page crawl
 * 
 * @param bytes Size of the page in bytes
 */
void stats_page_crawled(size_t bytes);

/**
 * Record a failed page fetch
 */
void stats_page_failed(void);

/**
 * Record extracted links
 * 
 * @param count Number of links extracted
 */
void stats_links_extracted(int count);

/**
 * Record filtered links
 * 
 * @param count Number of links filtered
 */
void stats_links_filtered(int count);

/**
 * Get current statistics
 * 
 * @return Pointer to statistics structure
 */
CrawlStats* get_stats(void);

/**
 * Print real-time progress update
 */
void print_progress(void);

/**
 * Generate and save final summary report
 * 
 * @param filename Output filename for report
 * @return 0 on success, -1 on failure
 */
int save_summary_report(const char *filename);

/**
 * Print summary to console
 */
void print_summary(void);

/**
 * Cleanup statistics
 */
void cleanup_stats(void);

#endif /* IO_H */
