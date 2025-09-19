#ifndef GET_HASH
#define GET_HASH

#include "stdint.h"
#include "stdbool.h"

uint32_t hash(const char* ptr);
uint32_t hash_uint32(uint32_t key);

#endif
