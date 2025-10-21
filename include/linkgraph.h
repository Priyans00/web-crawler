// linkgraph.h - Link graph tracking

#ifndef LINKGRAPH_H
#define LINKGRAPH_H

#include "crawler.h"

int init_link_graph(void);
int add_link(const char *source, const char *target);
int update_link_graph(const char *source, char **targets, int count);
 */
int update_link_graph(const char *source, char **targets, int count);

/**
 * Save the link graph to a file
 * 
 * @param filename The output filename
 * @return 0 on success, -1 on failure
 */
int save_link_graph(const char *filename);

/**
 * Get the number of edges in the graph
 * 
 * @return Number of edges
 */
int link_graph_size(void);

/**
 * Cleanup and free the link graph
 */
void cleanup_link_graph(void);

#endif /* LINKGRAPH_H */
