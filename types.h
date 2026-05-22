#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <assert.h>

#define ARR_SZ(a) (sizeof(a) / sizeof(a[0]))
#define KEY_SPACE_SZ 26

#define KEY_POS(c) ((c) - 'a')
#define KEY_POS_A(c) ({ \
    unsigned pos = KEY_POS(c); \
    assert(pos < 26); \
    pos; \
})

typedef uint32_t keyset_t;

void keyset_init(keyset_t *set, char key, const char *neigh_keys);
void keyset_init_any(keyset_t *set);
bool keyset_has_key(const keyset_t *set, char key);

struct key_info {
    char key;
    char *neigh_keys;
    keyset_t neigh_set;
};

struct keys_map {
    struct key_info keys[KEY_SPACE_SZ];
    struct key_info any; // first key special case;
};

void keys_map_init(struct keys_map *map);
const struct key_info *key_map_find(const struct keys_map *map, char c);

