// config.h - Crawler configuration

#ifndef CONFIG_H
#define CONFIG_H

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

/* Default output directory for downloaded pages */
#ifndef OUTPUT_DIR
#define OUTPUT_DIR "./data/pages"
#endif

/* ============================================ */
/*           URL CONFIGURATION                  */
/* ============================================ */

/* Maximum length of a URL */
#ifndef MAX_URL_LENGTH
#define MAX_URL_LENGTH 2048
#endif

/* Maximum length of a filename */
#ifndef MAX_FILENAME_LENGTH
#define MAX_FILENAME_LENGTH 256
#endif

/* ============================================ */
/*           PERFORMANCE TUNING                 */
/* ============================================ */

/* Hash table size for visited URLs (prime number recommended) */
#ifndef HASH_TABLE_SIZE
#define HASH_TABLE_SIZE 10007
#endif

/* Initial capacity for link list */
#ifndef INITIAL_LINK_CAPACITY
#define INITIAL_LINK_CAPACITY 50
#endif

/* ============================================ */
/*           NETWORK CONFIGURATION              */
/* ============================================ */

/* Timeout for HTTP requests in seconds */
#ifndef HTTP_TIMEOUT
#define HTTP_TIMEOUT 30
#endif

/* Maximum number of redirects to follow */
#ifndef MAX_REDIRECTS
#define MAX_REDIRECTS 5
#endif

/* Follow HTTP redirects */
#ifndef FOLLOW_REDIRECTS
#define FOLLOW_REDIRECTS 1
#endif

/* ============================================ */
/*           STORAGE CONFIGURATION              */
/* ============================================ */

/* Directory permissions (Unix-like systems) */
#ifndef DIR_PERMISSIONS
#define DIR_PERMISSIONS 0755
#endif

/* Link graph output file */
#ifndef LINKGRAPH_FILE
#define LINKGRAPH_FILE "./data/links/linkgraph.txt"
#endif

/* ============================================ */
/*           FEATURE FLAGS                      */
/* ============================================ */

/* Respect robots.txt (not yet implemented) */
#ifndef RESPECT_ROBOTS_TXT
#define RESPECT_ROBOTS_TXT 1
#endif

/* Enable verbose logging */
#ifndef VERBOSE_LOGGING
#define VERBOSE_LOGGING 1
#endif

/* Save page metadata (not yet implemented) */
#ifndef SAVE_METADATA
#define SAVE_METADATA 0
#endif

#endif /* CONFIG_H */
