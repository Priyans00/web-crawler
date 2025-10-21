// linkgraph.c - Link graph management

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/linkgraph.h"
#include "../include/utils.h"

static LinkGraph *graph = NULL;

int init_link_graph(void) {
    printf("[LINKGRAPH] Initializing link graph...\n");
    
    graph = (LinkGraph *)malloc(sizeof(LinkGraph));
    if (!graph) {
        fprintf(stderr, "Error: Failed to allocate LinkGraph\n");
        return -1;
    }
    
    graph->edges = NULL;
    graph->edge_count = 0;
    
    printf("[LINKGRAPH] Link graph initialized successfully\n");
    return 0;
}

int add_link(const char *source, const char *target) {
    if (!graph) {
        fprintf(stderr, "Error: Link graph not initialized\n");
        return -1;
    }
    
    printf("[LINKGRAPH] Adding edge: %s -> %s\n", source, target);
    
    LinkEdge *edge = (LinkEdge *)malloc(sizeof(LinkEdge));
    if (!edge) {
        fprintf(stderr, "Error: Failed to allocate LinkEdge\n");
        return -1;
    }
    
    edge->source = str_duplicate(source);
    edge->target = str_duplicate(target);
    
    if (!edge->source || !edge->target) {
        fprintf(stderr, "Error: Failed to duplicate URL strings\n");
        if (edge->source) free(edge->source);
        if (edge->target) free(edge->target);
        free(edge);
        return -1;
    }
    
    /* Add to linked list */
    edge->next = graph->edges;
    graph->edges = edge;
    graph->edge_count++;
    
    return 0;
}

/**
 * Update the link graph with links from a page
 */
int update_link_graph(const char *source, char **targets, int count) {
    printf("[LINKGRAPH] Updating graph with %d links from: %s\n", count, source);
    
    for (int i = 0; i < count; i++) {
        if (add_link(source, targets[i]) != 0) {
            fprintf(stderr, "Warning: Failed to add link to graph\n");
        }
    }
    
    printf("[LINKGRAPH] Total edges in graph: %d\n", graph->edge_count);
    return 0;
}

/**
 * Save the link graph to a file
 */
int save_link_graph(const char *filename) {
    printf("[LINKGRAPH] Saving link graph to: %s\n", filename);
    
    if (!graph) {
        fprintf(stderr, "Error: Link graph not initialized\n");
        return -1;
    }
    
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        fprintf(stderr, "Error: Failed to open file for writing: %s\n", filename);
        return -1;
    }
    
    fprintf(fp, "# Link Graph\n");
    fprintf(fp, "# Format: SOURCE -> TARGET\n");
    fprintf(fp, "# Total Edges: %d\n\n", graph->edge_count);
    
    LinkEdge *current = graph->edges;
    while (current) {
        fprintf(fp, "%s -> %s\n", current->source, current->target);
        current = current->next;
    }
    
    fclose(fp);
    printf("[LINKGRAPH] Link graph saved successfully (%d edges)\n", graph->edge_count);
    
    return 0;
}

/**
 * Get the number of edges in the graph
 */
int link_graph_size(void) {
    return graph ? graph->edge_count : 0;
}

/**
 * Cleanup and free the link graph
 */
void cleanup_link_graph(void) {
    printf("[LINKGRAPH] Cleaning up link graph...\n");
    
    if (!graph) {
        return;
    }
    
    LinkEdge *current = graph->edges;
    while (current) {
        LinkEdge *next = current->next;
        free(current->source);
        free(current->target);
        free(current);
        current = next;
    }
    
    free(graph);
    graph = NULL;
    
    printf("[LINKGRAPH] Link graph cleaned up\n");
}
