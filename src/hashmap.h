#ifndef HASH_MAP
#define HASH_MAP

#include "stdint.h"
#include "stddef.h"

typedef struct bucket bucket_t;

typedef struct bucket {
    const char* key;
    void* value;
    bucket_t* next;
} bucket_t;

typedef struct hash_map_t {
    size_t size;
    bucket_t** buckets;
} hash_map_t;

hash_map_t* new_hash_map(size_t start_size);
void delete_hash_map(hash_map_t* hash_map);
void set_value_hash_map(hash_map_t* hash_map, const char* key, void* value);
void* get_value_hash_map(hash_map_t* hash_map, const char* key);

#endif
