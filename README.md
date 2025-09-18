# HashMap
Hash Map written in C

### Example
```c
#include "hashmap.h"
#include "stdio.h"

int main(int argc, char* argv[]) {
    hash_map_t* hm = new_hash_map(30);
    set_value_hash_map(hm, "aboba", "aboba");

    printf("%s\n", get_value_hash_map(hm, "aboba"));
    set_value_hash_map(hm, "aboba", "aboba1");
    printf("%s\n", get_value_hash_map(hm, "aboba"));

    delete_hash_map(hm);
    return 0;
}
```
