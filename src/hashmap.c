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
        while(current != NULL) {\
            if(current->key.key_str != NULL) {
                free(current->key.key_str);
            }

            bucket_t* next = current->next;
            free(current);
            current = next;
        }
    }

    free(hash_map->buckets);
    free(hash_map);
}

void set_value_by_str_hash_map(hash_map_t* hash_map, const char* key, void* value) {
    if(hash_map == NULL || key == NULL) {
        return;
    }

    uint32_t hashed_key = hash(key);
    size_t index = hashed_key % hash_map->size;

    bucket_t* current = hash_map->buckets[index];
    while (current != NULL) {
        if (strcmp(current->key.key_str, key) == 0) {
            // value can be string ??
            current->value = value;
            return;
        }

        current = current->next;
    }

    bucket_t* bucket = (bucket_t*)malloc(sizeof(bucket_t));
    if(bucket == NULL) {
        return;
    }

    bucket->key.key_str = strdup(key);
    if(bucket->key.key_str == NULL) {
        free(bucket);
        return;
    }

    bucket->value = value;
    bucket->next = hash_map->buckets[index];
    hash_map->buckets[index] = bucket;
}

void set_value_by_int_hash_map(hash_map_t* hash_map, uint32_t key, void* value) {
    if(hash_map == NULL) {
        return;
    }

    uint32_t hashed_key = hash_uint32(key);
    size_t index = hashed_key % hash_map->size;

    bucket_t* current = hash_map->buckets[index];
    while(current != NULL) {
        if(current->key.key_int == key) {
            // value can be string ??
            current->value = value;
            return;
        }

        current->next;
    }

    bucket_t* bucket = (bucket_t*)malloc(sizeof(bucket_t));
    if(bucket == NULL) {
        return;
    }

    bucket->key.key_int = key;
    bucket->value = value;
    bucket->next = hash_map->buckets[index];
    hash_map->buckets[index] = bucket;
}

void* get_value_by_str_hash_map(hash_map_t* hash_map, const char* key) {
    if(hash_map == NULL || key == NULL) {
        return NULL;
    }

    uint32_t hashed_key = hash(key);
    size_t index = hashed_key % hash_map->size;

    bucket_t* current = hash_map->buckets[index];
    while(current != NULL) {
        if(strcmp(current->key.key_str, key) == 0) {
            return current->value;
        }

        current = current->next;
    }

    return NULL;
}

void* get_value_by_int_hash_map(hash_map_t* hash_map, uint32_t key) {
    if(hash_map == NULL) {
        return NULL;
    }

    uint32_t hashed_key = hash_uint32(key);
    size_t index = hashed_key % hash_map->size;

    bucket_t* current = hash_map->buckets[index];
    while(current != NULL) {
        if(current->key.key_int == key) {
            return current->value;
        }

        current = current->next;
    }

    return NULL;
}
