// storage.h - Page storage

#ifndef STORAGE_H
#define STORAGE_H

int init_storage(const char *output_dir);
int store_content(const char *url, const char *content, size_t size);
void cleanup_storage(void);

#endif /* STORAGE_H */
