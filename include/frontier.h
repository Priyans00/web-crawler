// frontier.h - URL queue

#ifndef FRONTIER_H
#define FRONTIER_H

#include <stdbool.h>
#include "crawler.h"

int init_frontier(void);
int add_to_frontier(const char *url, int depth);
int get_next_url(char *url, int *depth);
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

#endif /* FRONTIER_H */
