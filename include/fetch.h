// fetch.h - HTTP fetching

#ifndef FETCH_H
#define FETCH_H

#include <stddef.h>

typedef struct {
    char *data;
    size_t size;
    int status_code;
} PageData;

PageData* fetch_page(const char *url, const char *user_agent);

/**
 * Free page data structure
 * 
 * @param page The page data to free
 */
void free_page_data(PageData *page);

/**
 * Initialize libcurl (call once at startup)
 * 
 * @return 0 on success, -1 on failure
 */
int init_fetch(void);

/**
 * Cleanup libcurl (call once at shutdown)
 */
void cleanup_fetch(void);

#endif /* FETCH_H */
