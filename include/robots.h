// robots.h - Robots.txt handler (stub)

#ifndef ROBOTS_H
#define ROBOTS_H

#include <stdbool.h>

typedef struct {
    char *user_agent;
    char **disallowed_paths;
    int disallow_count;
    char **allowed_paths;
    int allow_count;
    int crawl_delay;
} RobotsRules;

int init_robots(void);

/**
 * Fetch and parse robots.txt for a domain
 * 
 * @param domain The domain to fetch robots.txt from
 * @return RobotsRules structure, or NULL on error
 */
RobotsRules* fetch_robots_txt(const char *domain);

/**
 * Check if a URL is allowed by robots.txt rules
 * 
 * @param rules The robots.txt rules
 * @param url The URL to check
 * @return true if allowed, false if disallowed
 */
bool is_url_allowed(const RobotsRules *rules, const char *url);

/**
 * Free robots rules structure
 * 
 * @param rules The rules to free
 */
void free_robots_rules(RobotsRules *rules);

/**
 * Cleanup robots handler
 */
void cleanup_robots(void);

#endif /* ROBOTS_H */
