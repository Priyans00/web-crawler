// parse.c - HTML parsing with libxml2

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <libxml/HTMLparser.h>
#include <libxml/xpath.h>
#include <libxml/uri.h>
#include "../include/parse.h"
#include "../include/utils.h"

#define INITIAL_LINK_CAPACITY 50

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

static void add_link(LinkList *list, const char *link) {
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
    
    list->links[list->count] = strdup(link);
    if (!list->links[list->count]) {
        fprintf(stderr, "Error: Failed to duplicate link string\n");
        return -1;
    }
    list->count++;
    return 0;
}

/**
 * Parse HTML content and extract links
 */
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

/**
 * Free link list structure
 */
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
