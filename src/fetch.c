// fetch.c - HTTP fetching with libcurl

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include "../include/fetch.h"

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

/**
 * Fetch a page from the given URL
 */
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
