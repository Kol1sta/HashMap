#include "hash.h"
#include "stdlib.h"
#include "string.h"
#include "stdint.h"
#include "stdbool.h"

static uint32_t unaligned_load(const char* ptr) {
    uint32_t result;
    memcpy(&result, ptr, sizeof(result));
    return result;
}

uint32_t hash(const char* ptr) {
    size_t len = strlen(ptr);
    uint32_t seed = 10;

    const uint32_t m = 0x5bd1e995;
    uint32_t hash_val = seed ^ (uint32_t)len;
    const char* buf = ptr;

    // Mix 4 bytes at a time into the hash
    while(len >= 4) {
        uint32_t k = unaligned_load(buf);
        k *= m;
        k ^= k >> 24;
        k *= m;
        hash_val *= m;
        hash_val ^= k;
        buf += 4;
        len -= 4;
    }

    uint32_t k = 0;
    // Handle the last few bytes of the input array
    switch(len) {
        case 3:
            k |= (uint8_t)buf[2] << 16;
            // fallthrough
        case 2:
            k |= (uint8_t)buf[1] << 8;
            // fallthrough
        case 1:
            k |= (uint8_t)buf[0];
            k *= m;
            hash_val ^= k;
            break;
        default:
            break;
    }

    // Do a few final mixes of the hash
    hash_val ^= hash_val >> 13;
    hash_val *= m;
    hash_val ^= hash_val >> 15;

    return hash_val;
}

uint32_t hash_uint32(uint32_t key) {
    key = ((key >> 16) ^ key) * 0x45d9f3b;
    key = ((key >> 16) ^ key) * 0x45d9f3b;
    key = (key >> 16) ^ key;
    return key;
}
