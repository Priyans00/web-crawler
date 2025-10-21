// storage.c - Page content storage

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>
#include "../include/storage.h"
#include "../include/utils.h"

static char *output_directory = NULL;
static int file_counter = 0;

static int create_directory(const char *path) {
#ifdef _WIN32
    return mkdir(path);
#else
    return mkdir(path, 0755);
#endif
}

int init_storage(const char *output_dir) {
    printf("[STORAGE] Initializing storage system...\n");
    printf("[STORAGE] Output directory: %s\n", output_dir ? output_dir : "./data/pages");
    
    const char *dir = output_dir ? output_dir : "./data/pages";
    
    struct stat st = {0};
    if (stat(dir, &st) == -1) {
        printf("[STORAGE] Creating directory: %s\n", dir);
        
        char parent_dir[512];
        strncpy(parent_dir, dir, sizeof(parent_dir) - 1);
        parent_dir[sizeof(parent_dir) - 1] = '\0';
        
        char *last_slash = strrchr(parent_dir, '/');
        if (!last_slash) {
            last_slash = strrchr(parent_dir, '\\');
        }
        
        if (last_slash) {
            *last_slash = '\0';
            if (stat(parent_dir, &st) == -1) {
                create_directory(parent_dir);
            }
        }
        
        if (create_directory(dir) != 0 && errno != EEXIST) {
            fprintf(stderr, "Error: Failed to create directory %s: %s\n", dir, strerror(errno));
            return -1;
        }
    }
    
    output_directory = str_duplicate(dir);
    if (!output_directory) {
        fprintf(stderr, "Error: Failed to duplicate output directory string\n");
        return -1;
    }
    
    file_counter = 0;
    printf("[STORAGE] Storage system initialized successfully\n");
    return 0;
}

/**
 * Store page content to disk
 */
int store_content(const char *url, const char *content, size_t size) {
    printf("[STORAGE] Storing page: %s (%zu bytes)\n", url, size);
    
    if (!output_directory) {
        fprintf(stderr, "Error: Storage not initialized\n");
        return -1;
    }
    
    /* Generate filename */
    char filename[1024];
    char *safe_name = url_to_filename(url);
    if (safe_name) {
        snprintf(filename, sizeof(filename), "%s/%s", output_directory, safe_name);
        free(safe_name);
    } else {
        /* Fallback to numbered files */
        snprintf(filename, sizeof(filename), "%s/page_%04d.html", output_directory, file_counter++);
    }
    
    /* Write to file */
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Error: Failed to open file %s for writing: %s\n", filename, strerror(errno));
        return -1;
    }
    
    size_t written = fwrite(content, 1, size, fp);
    fclose(fp);
    
    if (written != size) {
        fprintf(stderr, "Error: Failed to write complete content to file\n");
        return -1;
    }
    
    printf("[STORAGE] Successfully stored to: %s\n", filename);
    return 0;
}

/**
 * Cleanup storage system
 */
void cleanup_storage(void) {
    printf("[STORAGE] Cleaning up storage system...\n");
    
    if (output_directory) {
        free(output_directory);
        output_directory = NULL;
    }
    
    printf("[STORAGE] Storage system cleaned up\n");
}
