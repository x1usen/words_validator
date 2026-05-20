#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <assert.h>
#include <ctype.h>
#include <string.h>

#define ARR_SZ(a) (sizeof(a) / sizeof(a[0]))

#define KEY_SPACE_SZ 26
#define KEY_POS(c) ((c) - 'a')
#define KEY_POS_A(c) ({ \
    unsigned pos = KEY_POS(c); \
    assert(pos < 26); \
    pos; \
}) 

typedef uint32_t keyset_t;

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

struct key_info {
        char key;
        char *neigh_keys;
        keyset_t neigh_set;
};

#define _map_entry(_key, _keys) [KEY_POS(_key)] = { \
					.key = (_key), \
					.neigh_keys = (_keys), \
					.neigh_set = 0 }
// neighbours mapping for keys
struct key_info key_info_map[KEY_SPACE_SZ] = {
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
};
struct key_info anykey = { .key = '*', .neigh_keys = "", .neigh_set = 0 };

void key_info_init_keysets(void) {
        for (int i = 0; i < ARR_SZ(key_info_map); ++i) {
            struct key_info *e = &key_info_map[i];
            keyset_init(&e->neigh_set, e->key, e->neigh_keys);
        }
		keyset_init_any(&anykey.neigh_set);
}

struct key_info *key_info_get(char c) {
	return &key_info_map[KEY_POS_A(c)];
}

bool is_str_suits(const char *s) {
		struct key_info *prev_key = &anykey;
		bool seen_twice = false;
		
		for (const char *c = s; *c; ++c) {
			if (! isalpha(*c)) {
					return false;
			}
			if (! keyset_has_key(&prev_key->neigh_set, *c)) {
					return false;
			}

			struct key_info *cur_key = key_info_get(*c);
			if (cur_key == prev_key) { // same key found
				if (seen_twice) {
					return false;
				}
				seen_twice = true;
			} else {
				seen_twice = false;
			}

			prev_key = cur_key;
		}
		return true;
}

int main(int argc, char *argv[]) {
	key_info_init_keysets();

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

		if (is_str_suits(buf)) {
				++passed_cnt;
		}
    }

    if (! feof(stdin)) {
            fprintf(stderr, "input failed\n");
            return 1;
    }
	printf("suitable words count: %d\n", passed_cnt);
    return 0;
}

