#ifndef STATE_H
#define STATE_H

#include <stdbool.h>
#include "core.h"

int init_frontier(void);

int add_to_frontier(const char *url, int depth);

int get_next_url(char *url, int *depth);

bool is_frontier_empty(void);

int frontier_size(void);

void cleanup_frontier(void);

int init_visited(void);

int mark_visited(const char *url);

bool is_visited(const char *url);

int visited_count(void);

void cleanup_visited(void);

#endif
