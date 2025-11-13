#ifndef COMMON_H
#define COMMON_H

#include <stdbool.h>

#ifndef MAX_CRAWL_DEPTH
#define MAX_CRAWL_DEPTH 3
#endif

#ifndef MAX_PAGES
#define MAX_PAGES 10
#endif

#ifndef REQUEST_DELAY_MS
#define REQUEST_DELAY_MS 1000
#endif

#ifndef USER_AGENT
#define USER_AGENT "WebCrawler/1.0 (Educational; +https://github.com/yourrepo)"
#endif

#ifndef OUTPUT_DIR
#define OUTPUT_DIR "./data/pages"
#endif

#ifndef MAX_URL_LENGTH
#define MAX_URL_LENGTH 2048
#endif

#ifndef MAX_FILENAME_LENGTH
#define MAX_FILENAME_LENGTH 256
#endif

#ifndef HASH_TABLE_SIZE
#define HASH_TABLE_SIZE 10007
#endif

#ifndef INITIAL_LINK_CAPACITY
#define INITIAL_LINK_CAPACITY 50
#endif

#ifndef HTTP_TIMEOUT
#define HTTP_TIMEOUT 30
#endif

#ifndef MAX_REDIRECTS
#define MAX_REDIRECTS 5
#endif

#ifndef FOLLOW_REDIRECTS
#define FOLLOW_REDIRECTS 1
#endif

#ifndef DIR_PERMISSIONS
#define DIR_PERMISSIONS 0755
#endif

#ifndef LINKGRAPH_FILE
#define LINKGRAPH_FILE "./data/links/linkgraph.txt"
#endif

#ifndef RESPECT_ROBOTS_TXT
#define RESPECT_ROBOTS_TXT 1
#endif

#ifndef VERBOSE_LOGGING
#define VERBOSE_LOGGING 1
#endif

#ifndef SAVE_METADATA
#define SAVE_METADATA 0
#endif

char* normalize_url(const char *base_url, const char *url);

char* trim_whitespace(char *str);

bool is_valid_url(const char *url);

char* extract_domain(const char *url);

char* url_to_filename(const char *url);

char* str_duplicate(const char *str);

#endif /* COMMON_H */
