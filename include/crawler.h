// crawler.h - Core data structures

#ifndef CRAWLER_H
#define CRAWLER_H

#include <stddef.h>
#include <stdbool.h>

#define MAX_URL_LENGTH 2048
#define DEFAULT_MAX_DEPTH 3
#define DEFAULT_MAX_PAGES 5

typedef struct {
    int max_depth;
    int max_pages;
    int delay_ms;
    bool respect_robots;
    char *user_agent;
    char *output_dir;
} CrawlSettings;

typedef struct URLNode {
    char *url;
    int depth;
    struct URLNode *next;
} URLNode;

typedef struct LinkEdge {
    char *source;
    char *target;
    struct LinkEdge *next;  // Next edge in the graph
} LinkEdge;

/**
 * Link graph structure
 */
typedef struct {
    LinkEdge *edges;        // List of edges
    int edge_count;         // Number of edges
} LinkGraph;

/* Function prototypes */

/**
 * Initialize crawler with given settings
 * Returns 0 on success, -1 on failure
 */
int initialize_crawler(CrawlSettings *settings);

/**
 * Main crawl loop - orchestrates the crawling process
 */
void crawl(const char *seed_url, CrawlSettings *settings);

/**
 * Cleanup and free all resources
 */
void cleanup(void);

/**
 * Create default crawler settings
 */
CrawlSettings* create_default_settings(void);

/**
 * Free crawler settings
 */
void free_settings(CrawlSettings *settings);

#endif /* CRAWLER_H */
