#ifndef GET_HASH
#define GET_HASH

#include "stdint.h"
#include "stdbool.h"

uint32_t hash(const char* ptr);
bool compare(const char* str, uint32_t expected_hash);

#endif
