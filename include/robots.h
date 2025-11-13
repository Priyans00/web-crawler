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

RobotsRules* fetch_robots_txt(const char *domain);

bool is_url_allowed(const RobotsRules *rules, const char *url);

void free_robots_rules(RobotsRules *rules);

void cleanup_robots(void);

#endif
