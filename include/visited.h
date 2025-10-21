// visited.h - Visited URL tracking

#ifndef VISITED_H
#define VISITED_H

#include <stdbool.h>

int init_visited(void);
int mark_visited(const char *url);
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

#endif /* VISITED_H */
