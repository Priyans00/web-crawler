// utils.h - Helper functions

#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>

char* normalize_url(const char *base_url, const char *url);
char* trim_whitespace(char *str);

/**
 * Check if a URL is valid (basic validation)
 * 
 * @param url The URL to validate
 * @return true if valid, false otherwise
 */
bool is_valid_url(const char *url);

/**
 * Extract domain from URL
 * 
 * @param url The URL
 * @return Newly allocated domain string, or NULL on error
 *         Caller must free the returned string
 */
char* extract_domain(const char *url);

/**
 * Create a filename from a URL for storage
 * 
 * @param url The URL
 * @return Newly allocated filename string
 *         Caller must free the returned string
 */
char* url_to_filename(const char *url);

/**
 * String duplication helper (portable strdup)
 * 
 * @param str The string to duplicate
 * @return Newly allocated copy of the string
 *         Caller must free the returned string
 */
char* str_duplicate(const char *str);

#endif /* UTILS_H */
