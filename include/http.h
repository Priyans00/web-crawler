// http.h - HTTP fetching and HTML parsing

#ifndef HTTP_H
#define HTTP_H

#include <stddef.h>

/* ============================================ */
/*           HTTP FETCHING                      */
/* ============================================ */

/**
 * Page data structure containing fetched content
 */
typedef struct {
    char *data;
    size_t size;
    int status_code;
} PageData;

/**
 * Fetch a page from the given URL
 * 
 * @param url The URL to fetch
 * @param user_agent The user agent string to use
 * @return PageData structure containing the fetched content, or NULL on error
 *         Caller must free with free_page_data()
 */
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

/* ============================================ */
/*           HTML PARSING                       */
/* ============================================ */

/**
 * Link list structure for extracted links
 */
typedef struct {
    char **links;
    int count;
    int capacity;
} LinkList;

/**
 * Parse HTML content and extract links
 * 
 * @param html The HTML content to parse
 * @param base_url The base URL for resolving relative links
 * @return LinkList structure containing extracted links, or NULL on error
 *         Caller must free with free_link_list()
 */
LinkList* parse_page(const char *html, const char *base_url);

/**
 * Free link list structure
 * 
 * @param list The link list to free
 */
void free_link_list(LinkList *list);

/**
 * Initialize HTML parser (call once at startup)
 * 
 * @return 0 on success, -1 on failure
 */
int init_parser(void);

/**
 * Cleanup HTML parser (call once at shutdown)
 */
void cleanup_parser(void);

#endif /* HTTP_H */
