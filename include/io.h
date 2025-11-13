#ifndef IO_H
#define IO_H

#include <time.h>
#include <stdbool.h>
#include <stddef.h>

int init_storage(const char *output_dir);

int store_content(const char *url, const char *content, size_t size);

void cleanup_storage(void);

typedef struct {
    int pages_crawled;
    int pages_failed;
    int links_extracted;
    int links_filtered;
    int bytes_downloaded;
    time_t start_time;
    time_t end_time;
    char *seed_url;
    int word_count;
} CrawlStats;

int init_stats(const char *seed_url);

void stats_page_crawled(size_t bytes);

void stats_page_failed(void);

void stats_links_extracted(int count);

void stats_links_filtered(int count);

void stats_word_found(int count);

CrawlStats* get_stats(void);

void print_progress(void);

int save_summary_report(const char *filename);

void print_summary(void);

void cleanup_stats(void);

#endif
