// common.c - URL and string utilities

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <libxml/uri.h>
#include <libxml/tree.h>
#include "../include/common.h"

char* str_duplicate(const char *str) {
    if (!str) {
        return NULL;
    }
    
    size_t len = strlen(str);
    char *dup = (char *)malloc(len + 1);
    if (dup) {
        memcpy(dup, str, len + 1);
    }
    return dup;
}

char* trim_whitespace(char *str) {
    if (!str) {
        return NULL;
    }
    
    while (isspace((unsigned char)*str)) {
        str++;
    }
    
    if (*str == '\0') {
        return str;
    }
    
    char *end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) {
        end--;
    }
    *(end + 1) = '\0';
    
    return str;
}

bool is_valid_url(const char *url) {
    if (!url || strlen(url) == 0) {
        return false;
    }
    
    if (strncmp(url, "http://", 7) == 0 || strncmp(url, "https://", 8) == 0) {
        return true;
    }
    
    return false;
}

char* normalize_url(const char *base_url, const char *url) {
    if (!url) {
        return NULL;
    }
    
    if (is_valid_url(url)) {
        char *dup = str_duplicate(url);
        if (dup) {
            char *fragment = strchr(dup, '#');
            if (fragment) {
                *fragment = '\0';
            }
        }
        return dup;
    }
    
    /* If no base URL, can't resolve relative URL */
    if (!base_url || !is_valid_url(base_url)) {
        return NULL;
    }
    
    /* Use libxml2's URI resolution */
    xmlChar *resolved = xmlBuildURI((xmlChar *)url, (xmlChar *)base_url);
    if (!resolved) {
        return NULL;
    }
    
    char *result = str_duplicate((char *)resolved);
    xmlFree(resolved);
    
    /* Remove fragment if present */
    if (result) {
        char *fragment = strchr(result, '#');
        if (fragment) {
            *fragment = '\0';
        }
    }
    
    return result;
}

/**
 * Extract domain from URL
 */
char* extract_domain(const char *url) {
    if (!url || !is_valid_url(url)) {
        return NULL;
    }
    
    xmlURIPtr uri = xmlParseURI(url);
    if (!uri) {
        return NULL;
    }
    
    char *domain = NULL;
    if (uri->server) {
        domain = str_duplicate(uri->server);
    }
    
    xmlFreeURI(uri);
    return domain;
}

/**
 * Create a filename from a URL for storage
 */
char* url_to_filename(const char *url) {
    if (!url) {
        return NULL;
    }
    
    /* Create a safe filename by replacing special characters */
    char *filename = str_duplicate(url);
    if (!filename) {
        return NULL;
    }
    
    /* Replace protocol separator */
    char *ptr = filename;
    while (*ptr) {
        if (*ptr == ':' || *ptr == '/' || *ptr == '\\' || 
            *ptr == '?' || *ptr == '&' || *ptr == '=' || 
            *ptr == '#' || *ptr == '%') {
            *ptr = '_';
        }
        ptr++;
    }
    
    /* Truncate if too long */
    if (strlen(filename) > 200) {
        filename[200] = '\0';
    }
    
    /* Append .html extension */
    char *result = (char *)malloc(strlen(filename) + 6);
    if (result) {
        sprintf(result, "%s.html", filename);
    }
    
    free(filename);
    return result;
}
