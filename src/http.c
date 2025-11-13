#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <curl/curl.h>
#include <libxml/HTMLparser.h>
#include <libxml/xpath.h>
#include <libxml/uri.h>
#include "../include/http.h"
#include "../include/common.h"

#define INITIAL_LINK_CAPACITY 50

static size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userdata) {
    size_t realsize = size * nmemb;
    PageData *page = (PageData *)userdata;
    
    char *temp = realloc(page->data, page->size + realsize + 1);
    if (temp == NULL) {
        fprintf(stderr, "Error: Not enough memory for page data\n");
        return 0;
    }
    
    page->data = temp;
    memcpy(&(page->data[page->size]), ptr, realsize);
    page->size += realsize;
    page->data[page->size] = '\0';
    
    return realsize;
}

int init_fetch(void) {
    printf("[FETCH] Initializing libcurl...\n");
    CURLcode res = curl_global_init(CURL_GLOBAL_DEFAULT);
    if (res != CURLE_OK) {
        fprintf(stderr, "Error: curl_global_init() failed: %s\n", curl_easy_strerror(res));
        return -1;
    }
    printf("[FETCH] libcurl initialized successfully\n");
    return 0;
}

void cleanup_fetch(void) {
    printf("[FETCH] Cleaning up libcurl...\n");
    curl_global_cleanup();
}

PageData* fetch_page(const char *url, const char *user_agent) {
    printf("[FETCH] Fetching URL: %s\n", url);
    
    CURL *curl;
    CURLcode res;
    PageData *page = NULL;
    
    page = (PageData *)malloc(sizeof(PageData));
    if (page == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for PageData\n");
        return NULL;
    }
    
    page->data = malloc(1);
    page->size = 0;
    page->status_code = 0;
    
    if (page->data == NULL) {
        fprintf(stderr, "Error: Failed to allocate initial memory for page content\n");
        free(page);
        return NULL;
    }
    page->data[0] = '\0';
    
    curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "Error: Failed to initialize CURL handle\n");
        free(page->data);
        free(page);
        return NULL;
    }
    
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)page);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, user_agent ? user_agent : "WebCrawler/1.0");
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_MAXREDIRS, 5L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 30L);
    
    res = curl_easy_perform(curl);
    
    if (res != CURLE_OK) {
        fprintf(stderr, "Error: curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        free(page->data);
        free(page);
        curl_easy_cleanup(curl);
        return NULL;
    }
    
    long response_code;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
    page->status_code = (int)response_code;
    
    printf("[FETCH] Successfully fetched %zu bytes (HTTP %d)\n", page->size, page->status_code);
    
    curl_easy_cleanup(curl);
    
    return page;
}

void free_page_data(PageData *page) {
    if (page) {
        if (page->data) {
            free(page->data);
        }
        free(page);
    }
}

int init_parser(void) {
    printf("[PARSE] Initializing libxml2 parser...\n");
    xmlSetGenericErrorFunc(NULL, NULL);
    printf("[PARSE] Parser initialized successfully\n");
    return 0;
}

void cleanup_parser(void) {
    printf("[PARSE] Cleaning up libxml2...\n");
    xmlCleanupParser();
}

static int add_link_to_list(LinkList *list, const char *link) {
    if (list->count >= list->capacity) {
        int new_capacity = list->capacity * 2;
        char **new_links = (char **)realloc(list->links, new_capacity * sizeof(char *));
        if (!new_links) {
            fprintf(stderr, "Error: Failed to expand link list\n");
            return -1;
        }
        list->links = new_links;
        list->capacity = new_capacity;
    }
    
    list->links[list->count] = str_duplicate(link);
    if (!list->links[list->count]) {
        fprintf(stderr, "Error: Failed to duplicate link string\n");
        return -1;
    }
    list->count++;
    return 0;
}

LinkList* parse_page(const char *html, const char *base_url) {
    printf("[PARSE] Parsing HTML content (base URL: %s)...\n", base_url ? base_url : "none");
    
    if (!html) {
        fprintf(stderr, "Error: NULL HTML content\n");
        return NULL;
    }
    
    LinkList *list = (LinkList *)malloc(sizeof(LinkList));
    if (!list) {
        fprintf(stderr, "Error: Failed to allocate LinkList\n");
        return NULL;
    }
    
    list->links = (char **)malloc(INITIAL_LINK_CAPACITY * sizeof(char *));
    if (!list->links) {
        fprintf(stderr, "Error: Failed to allocate links array\n");
        free(list);
        return NULL;
    }
    list->count = 0;
    list->capacity = INITIAL_LINK_CAPACITY;
    
    htmlDocPtr doc = htmlReadMemory(html, strlen(html), base_url, NULL, 
                                    HTML_PARSE_NOERROR | HTML_PARSE_NOWARNING);
    if (!doc) {
        fprintf(stderr, "Error: Failed to parse HTML document\n");
        free(list->links);
        free(list);
        return NULL;
    }
    
    xmlXPathContextPtr xpath_ctx = xmlXPathNewContext(doc);
    if (!xpath_ctx) {
        fprintf(stderr, "Error: Failed to create XPath context\n");
        xmlFreeDoc(doc);
        free(list->links);
        free(list);
        return NULL;
    }
    
    xmlXPathObjectPtr xpath_obj = xmlXPathEvalExpression((xmlChar *)"//a[@href]", xpath_ctx);
    if (!xpath_obj) {
        fprintf(stderr, "Error: Failed to evaluate XPath expression\n");
        xmlXPathFreeContext(xpath_ctx);
        xmlFreeDoc(doc);
        free(list->links);
        free(list);
        return NULL;
    }
    
    xmlNodeSetPtr nodes = xpath_obj->nodesetval;
    if (nodes) {
        for (int i = 0; i < nodes->nodeNr; i++) {
            xmlChar *href = xmlGetProp(nodes->nodeTab[i], (xmlChar *)"href");
            if (href) {
                char *normalized = normalize_url(base_url, (char *)href);
                if (normalized) {
                    add_link_to_list(list, normalized);
                    free(normalized);
                }
                xmlFree(href);
            }
        }
    }
    
    printf("[PARSE] Extracted %d links\n", list->count);
    
    xmlXPathFreeObject(xpath_obj);
    xmlXPathFreeContext(xpath_ctx);
    xmlFreeDoc(doc);
    
    return list;
}

void free_link_list(LinkList *list) {
    if (list) {
        if (list->links) {
            for (int i = 0; i < list->count; i++) {
                if (list->links[i]) {
                    free(list->links[i]);
                }
            }
            free(list->links);
        }
        free(list);
    }
}

int count_word_in_text(const char *html, const char *word) {
    if (!html || !word || strlen(word) == 0) {
        return 0;
    }
    
    int count = 0;
    size_t word_len = strlen(word);
    
    char *lower_word = (char *)malloc(word_len + 1);
    if (!lower_word) {
        return 0;
    }
    
    for (size_t i = 0; i < word_len; i++) {
        lower_word[i] = tolower((unsigned char)word[i]);
    }
    lower_word[word_len] = '\0';
    
    size_t html_len = strlen(html);
    char *lower_html = (char *)malloc(html_len + 1);
    if (!lower_html) {
        free(lower_word);
        return 0;
    }
    
    for (size_t i = 0; i < html_len; i++) {
        lower_html[i] = tolower((unsigned char)html[i]);
    }
    lower_html[html_len] = '\0';
    
    const char *ptr = lower_html;
    while ((ptr = strstr(ptr, lower_word)) != NULL) {
        size_t pos = ptr - lower_html;
        
        int is_word_boundary_before = (pos == 0) || !isalnum((unsigned char)lower_html[pos - 1]);
        int is_word_boundary_after = (pos + word_len >= html_len) || !isalnum((unsigned char)lower_html[pos + word_len]);
        
        if (is_word_boundary_before && is_word_boundary_after) {
            count++;
        }
        
        ptr++;
    }
    
    free(lower_word);
    free(lower_html);
    
    return count;
}

