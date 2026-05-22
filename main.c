#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "types.h"

const char *does_str_suit(const struct keys_map *map, const char *s) {
    const struct key_info *prev_info = &map->any;
    bool seen_twice = false;

    while (*s) {
        char c = *s++;
        if (! isalpha(c)) {
            return "E1: not an alphabet key";
        }
        c = tolower(c);
        if (! keyset_has_key(&prev_info->neigh_set, c)) {
            return "E2: not a neigbour key";
        }

        const struct key_info *cur_info = key_map_find(map, c);
        if (cur_info == prev_info) { // same key found
            if (seen_twice) {
                return "E3: more than 2 duplicates found";
            }
            seen_twice = true;
        } else {
            seen_twice = false;
        }

        prev_info = cur_info;
    }
    return NULL;
}

#define _map_entry(_key, _keys) [KEY_POS(_key)] = { \
                    .key = (_key), \
                    .neigh_keys = (_keys), \
                    .neigh_set = 0 }

struct keys_map map = {
    .any = { .key = '*'  /* not used */, .neigh_keys = "" /* not_used */, .neigh_set = 0 },

    .keys = {
        _map_entry('q', "wsa"),
        _map_entry('w', "edsaq"),
        _map_entry('e', "rfdsw"),
        _map_entry('r', "tgfde"),
        _map_entry('t', "yhgfr"),
        _map_entry('y', "ujhgt"),
        _map_entry('u', "ikjhy"),
        _map_entry('i', "olkjy"),
        _map_entry('o', "plki"),
        _map_entry('p', "lo"),
        // 2nd row
        _map_entry('a', "qwsxz"),
        _map_entry('s', "qwedcxza"),
        _map_entry('d', "werfvcxs"),
        _map_entry('f', "ertgbvcd"),
        _map_entry('g', "rtyhnbvf"),
        _map_entry('h', "tyujmnbg"),
        _map_entry('j', "yuikmnh"),
        _map_entry('k', "uiolmj"),
        _map_entry('l', "iopk"),
        // 3rd row
        _map_entry('z', "asx"),
        _map_entry('x', "asdcz"),
        _map_entry('c', "sdfvx"),
        _map_entry('v', "dfgbc"),
        _map_entry('b', "fghnv"),
        _map_entry('n', "ghjmb"),
        _map_entry('m', "hjkn"),
    },
};

int utest(void);

int main(int argc, char *argv[]) {
    if (argc == 2 && strcmp(argv[1], "utest") == 0) {
        return utest();
    }

    keys_map_init(&map);
    int passed_cnt = 0;
    char buf[64];

    while (fgets(buf, ARR_SZ(buf), stdin)) {
        if (*buf == '\n') { // skip empty lines
            continue;
        }

        // chopping last '\n' if any
        char *last_c = buf + strlen(buf) - 1;
        if (*last_c == '\n') {
            *last_c = '\0';
        }

        const char *reason = does_str_suit(&map, buf);
        if (! reason) {
            ++passed_cnt;
        }
#ifndef NDEBUG
        printf("%s: %s\n", buf, reason ?: "OK");
#endif
    }

    if (! feof(stdin)) {
        fprintf(stderr, "input failed\n");
        return 1;
    }
    printf("%d\n", passed_cnt);
    return 0;
}

int utest(void) {
    keyset_t set;
    keyset_init(&set, 'w', "yz");
    assert(keyset_has_key(&set, 'w') && keyset_has_key(&set, 'z') && !keyset_has_key(&set, 'x'));

    keyset_t any;
    keyset_init_any(&set);
    assert(keyset_has_key(&set , 'a') && keyset_has_key(&set, 'z'));

    return 0;
}
