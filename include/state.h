// state.h - Crawler state management (frontier queue and visited tracking)

#ifndef STATE_H
#define STATE_H

#include <stdbool.h>
#include "core.h"

/* ============================================ */
/*           FRONTIER (URL QUEUE)               */
/* ============================================ */

/**
 * Initialize the URL frontier queue
 * 
 * @return 0 on success, -1 on failure
 */
int init_frontier(void);

/**
 * Add a URL to the frontier queue
 * 
 * @param url The URL to add
 * @param depth The crawl depth of this URL
 * @return 0 on success, -1 on failure
 */
int add_to_frontier(const char *url, int depth);

/**
 * Get the next URL from the frontier queue
 * 
 * @param url Buffer to store the URL (must be at least MAX_URL_LENGTH)
 * @param depth Pointer to store the depth
 * @return 0 on success, -1 if frontier is empty
 */
int get_next_url(char *url, int *depth);

/**
 * Check if frontier is empty
 * 
 * @return true if empty, false otherwise
 */
bool is_frontier_empty(void);

/**
 * Get the number of URLs in the frontier
 * 
 * @return Number of URLs
 */
int frontier_size(void);

/**
 * Clear and free the frontier
 */
void cleanup_frontier(void);

/* ============================================ */
/*           VISITED URL TRACKING               */
/* ============================================ */

/**
 * Initialize the visited URL tracking set
 * 
 * @return 0 on success, -1 on failure
 */
int init_visited(void);

/**
 * Mark a URL as visited
 * 
 * @param url The URL to mark as visited
 * @return 0 on success, -1 on failure
 */
int mark_visited(const char *url);

/**
 * Check if a URL has been visited
 * 
 * @param url The URL to check
 * @return true if visited, false otherwise
 */
bool is_visited(const char *url);

/**
 * Get the number of visited URLs
 * 
 * @return Number of visited URLs
 */
int visited_count(void);

/**
 * Clear and free the visited set
 */
void cleanup_visited(void);

#endif /* STATE_H */
