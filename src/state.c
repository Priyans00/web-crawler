// state.c - Crawler state management (frontier queue and visited tracking)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/state.h"
#include "../include/common.h"

/* ============================================ */
/*           FRONTIER IMPLEMENTATION            */
/* ============================================ */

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

int frontier_size(void) {
    return frontier_count;
}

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

/* ============================================ */
/*           VISITED SET IMPLEMENTATION         */
/* ============================================ */

typedef struct HashNode {
    char *url;
    struct HashNode *next;
} HashNode;

static HashNode **hash_table = NULL;
static int visited_url_count = 0;

static unsigned long hash_function(const char *str) {
    unsigned long hash = 5381;
    int c;
    
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c;
    }
    
    return hash % HASH_TABLE_SIZE;
}

int init_visited(void) {
    printf("[VISITED] Initializing visited URL set...\n");
    
    hash_table = (HashNode **)calloc(HASH_TABLE_SIZE, sizeof(HashNode *));
    if (!hash_table) {
        fprintf(stderr, "Error: Failed to allocate hash table\n");
        return -1;
    }
    
    visited_url_count = 0;
    printf("[VISITED] Visited set initialized successfully\n");
    return 0;
}

int mark_visited(const char *url) {
    if (!hash_table) {
        fprintf(stderr, "Error: Visited set not initialized\n");
        return -1;
    }
    
    printf("[VISITED] Marking as visited: %s\n", url);
    
    unsigned long index = hash_function(url);
    
    /* Check if already exists */
    HashNode *current = hash_table[index];
    while (current) {
        if (strcmp(current->url, url) == 0) {
            printf("[VISITED] URL already marked as visited\n");
            return 0; /* Already visited */
        }
        current = current->next;
    }
    
    /* Add new entry */
    HashNode *node = (HashNode *)malloc(sizeof(HashNode));
    if (!node) {
        fprintf(stderr, "Error: Failed to allocate HashNode\n");
        return -1;
    }
    
    node->url = str_duplicate(url);
    if (!node->url) {
        fprintf(stderr, "Error: Failed to duplicate URL string\n");
        free(node);
        return -1;
    }
    
    node->next = hash_table[index];
    hash_table[index] = node;
    visited_url_count++;
    
    printf("[VISITED] Total visited URLs: %d\n", visited_url_count);
    
    return 0;
}

bool is_visited(const char *url) {
    if (!hash_table) {
        return false;
    }
    
    unsigned long index = hash_function(url);
    
    HashNode *current = hash_table[index];
    while (current) {
        if (strcmp(current->url, url) == 0) {
            return true;
        }
        current = current->next;
    }
    
    return false;
}

int visited_count(void) {
    return visited_url_count;
}

void cleanup_visited(void) {
    printf("[VISITED] Cleaning up visited set...\n");
    
    if (!hash_table) {
        return;
    }
    
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        HashNode *current = hash_table[i];
        while (current) {
            HashNode *next = current->next;
            free(current->url);
            free(current);
            current = next;
        }
    }
    
    free(hash_table);
    hash_table = NULL;
    visited_url_count = 0;
    
    printf("[VISITED] Visited set cleaned up\n");
}
