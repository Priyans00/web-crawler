#ifndef HTTP_H
#define HTTP_H

#include <stddef.h>

typedef struct {
    char *data;
    size_t size;
    int status_code;
} PageData;

PageData* fetch_page(const char *url, const char *user_agent);

void free_page_data(PageData *page);

int init_fetch(void);

void cleanup_fetch(void);

typedef struct {
    char **links;
    int count;
    int capacity;
} LinkList;

LinkList* parse_page(const char *html, const char *base_url);

int count_word_in_text(const char *html, const char *word);

void free_link_list(LinkList *list);

int init_parser(void);

void cleanup_parser(void);

#endif
