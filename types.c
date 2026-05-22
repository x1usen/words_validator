#include "types.h"

void keyset_init(keyset_t *set, char key, const char *neigh_keys) {
    // set the very same key for dups also
    *set = 1 << KEY_POS_A(key);
    for (const char *k = neigh_keys; *k; ++k) {
        *set |= 1 << KEY_POS_A(*k);
    }
}

void keyset_init_any(keyset_t *set) {
    *set = UINT32_MAX;
}

bool keyset_has_key(const keyset_t *set, char key) {
    return *set & 1 << KEY_POS_A(key);
}

void keys_map_init(struct keys_map *map) {
    for (int i = 0; i < ARR_SZ(map->keys); ++i) {
        struct key_info *e = &map->keys[i];
        keyset_init(&e->neigh_set, e->key, e->neigh_keys);
    }
    keyset_init_any(&map->any.neigh_set);
}

const struct key_info *key_map_find(const struct keys_map *map, char c) {
	return &map->keys[KEY_POS_A(c)];
}

