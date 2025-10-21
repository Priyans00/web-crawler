// frontier.c - URL queue for crawling

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/frontier.h"
#include "../include/utils.h"

static URLNode *frontier_head = NULL;
static URLNode *frontier_tail = NULL;
static int frontier_count = 0;

int init_frontier(void) {
    printf("[FRONTIER] Initializing URL frontier...\n");
    frontier_head = NULL;
    frontier_tail = NULL;
    frontier_count = 0;
    printf("[FRONTIER] Frontier initialized successfully\n");
    return 0;
}

int add_to_frontier(const char *url, int depth) {
    printf("[FRONTIER] Adding URL (depth %d): %s\n", depth, url);
    
    if (!url) {
        fprintf(stderr, "Error: NULL URL provided to frontier\n");
        return -1;
    }
    
    URLNode *node = (URLNode *)malloc(sizeof(URLNode));
    if (!node) {
        fprintf(stderr, "Error: Failed to allocate URLNode\n");
        return -1;
    }
    
    node->url = str_duplicate(url);
    if (!node->url) {
        fprintf(stderr, "Error: Failed to duplicate URL string\n");
        free(node);
        return -1;
    }
    
    node->depth = depth;
    node->next = NULL;
    
    if (frontier_tail) {
        frontier_tail->next = node;
        frontier_tail = node;
    } else {
        frontier_head = node;
        frontier_tail = node;
    }
    
    frontier_count++;
    printf("[FRONTIER] Frontier size: %d\n", frontier_count);
    
    return 0;
}

int get_next_url(char *url, int *depth) {
    if (!frontier_head) {
        return -1;
    }
    
    URLNode *node = frontier_head;
    
    strncpy(url, node->url, MAX_URL_LENGTH - 1);
    url[MAX_URL_LENGTH - 1] = '\0';
    *depth = node->depth;
    
    printf("[FRONTIER] Popping URL (depth %d): %s\n", *depth, url);
    
    frontier_head = node->next;
    if (!frontier_head) {
        frontier_tail = NULL;
    }
    
    free(node->url);
    free(node);
    
    frontier_count--;
    
    return 0;
}

bool is_frontier_empty(void) {
    return frontier_head == NULL;
}

/**
 * Get the number of URLs in the frontier
 */
int frontier_size(void) {
    return frontier_count;
}

/**
 * Clear and free the frontier
 */
void cleanup_frontier(void) {
    printf("[FRONTIER] Cleaning up frontier...\n");
    
    URLNode *current = frontier_head;
    while (current) {
        URLNode *next = current->next;
        free(current->url);
        free(current);
        current = next;
    }
    
    frontier_head = NULL;
    frontier_tail = NULL;
    frontier_count = 0;
    
    printf("[FRONTIER] Frontier cleaned up\n");
}
