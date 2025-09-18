#include "hashmap.h"
#include "utils/hash.h"
#include "stdlib.h"
#include "string.h"

hash_map_t* new_hash_map(size_t buckets_len) {
    hash_map_t* hash_map = (hash_map_t*)malloc(sizeof(hash_map_t));
    if(hash_map == NULL) {
        return NULL;
    }

    hash_map->size = buckets_len;
    hash_map->buckets = (bucket_t**)calloc(buckets_len, sizeof(bucket_t*));
    if(hash_map->buckets == NULL) {
        free(hash_map);
        return NULL;
    }

    return hash_map;
}

void delete_hash_map(hash_map_t* hash_map) {
    if(hash_map == NULL) {
        return;
    }

    for(int i = 0; i < hash_map->size; i++) {
        bucket_t* current = hash_map->buckets[i];
        while(current != NULL) {
            bucket_t* next = current->next;
            free(current);
            current = next;
        }
    }

    free(hash_map->buckets);
    free(hash_map);
}

void set_value_hash_map(hash_map_t* hash_map, const char* key, void* value) {
    if(hash_map == NULL || key == NULL) {
        return;
    }

    uint32_t hashed_key = hash(key);
    size_t index = hashed_key % hash_map->size;

    bucket_t* bucket = (bucket_t*)malloc(sizeof(bucket_t));
    if(bucket == NULL) {
        return;
    }

    bucket->key = strdup(key);
    bucket->value = value;
    bucket->next = NULL;

    bucket->next = hash_map->buckets[index];
    hash_map->buckets[index] = bucket;
}

void* get_value_hash_map(hash_map_t* hash_map, const char* key) {
    if(hash_map == NULL || key == NULL) {
        return NULL;
    }

    uint32_t hashed_key = hash(key);
    size_t index = hashed_key % hash_map->size;

    bucket_t* current = hash_map->buckets[index];
    while(current != NULL) {
        if(strcmp(current->key, key) == 0) {
            return current->value;
        }

        current = current->next;
    }

    return NULL;
}
