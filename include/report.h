// report.h - Crawl statistics

#ifndef REPORT_H
#define REPORT_H

#include <time.h>
#include <stdbool.h>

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

#endif /* REPORT_H */
