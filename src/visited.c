// visited.c - Hash set for visited URLs

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/visited.h"
#include "../include/utils.h"

#define HASH_TABLE_SIZE 10007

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

/**
 * Initialize the visited set
 */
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

/**
 * Mark a URL as visited
 */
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

/**
 * Check if a URL has been visited
 */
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

/**
 * Get the number of visited URLs
 */
int visited_count(void) {
    return visited_url_count;
}

/**
 * Clear and free the visited set
 */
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
