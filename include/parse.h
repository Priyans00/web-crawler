// parse.h - HTML parsing

#ifndef PARSE_H
#define PARSE_H

typedef struct {
    char **links;
    int count;
    int capacity;
} LinkList;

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

#endif /* PARSE_H */
