#include "kv.h"
#include <malloc.h>
#include <stddef.h>
#include <string.h>

int init(struct Store *store) {
    store->count = 0;
    return 0;
}

int put(struct Store *store, char *key, char *val) {
    for (size_t i = 0; i < store->count; i++) {
        struct Entry entr = store->entries[i];
        if (strcmp(key, entr.key) == 0) {
            if (strlen(val) <= strlen(entr.val)) {
                strncpy(entr.val, val, strlen(val) + 1);
                return 0;
            }
            // Need to reallocate memory.
            free(entr.val);
            size_t size_new_val = strlen(val) + 1;
            char *new_pt = malloc(size_new_val);
            if (new_pt == NULL)
                return -1;
            strncpy(entr.val, val, size_new_val);
            return 0;
        }
    }
    if (store->count == STORE_SIZE)
        return -1;
    size_t size_key = strlen(key) + 1;
    size_t size_val = strlen(val) + 1;
    char *key_cp = malloc(size_key);
    if (key_cp == NULL)
        return -1;
    for (size_t i = 0; i < size_key; i++) {
        *(key_cp + i) = *(key + i);
    }
    char *val_cp = malloc(size_val);
    if (val_cp == NULL) {
        free(key_cp);
        return -1;
    }
    for (size_t i = 0; i < size_val; i++) {
        *(val_cp + i) = *(val + i);
    }
    (store->entries)[store->count].key = key_cp;
    (store->entries)[store->count].val = val_cp;
    store->count++;
    return 0;
}

int get(struct Store *store, char *key, char **val) {
    for (size_t i = 0; i < store->count; i++) {
        struct Entry entr = store->entries[i];
        if (strcmp(key, entr.key) == 0) {
            *val = entr.val;
            return 0;
        }
    }
    *val = NULL;
    return 0;
}

int del(struct Store *store, char *key) {
    int found = -1;
    for (size_t i = 0; i < store->count; i++) {
        struct Entry entr = store->entries[i];
        if (strcmp(key, entr.key) == 0) {
            free(entr.key);
            free(entr.val);
            found = i;
            break;
        }
    }
    if (found == -1)
        return 0;
    for (size_t i = found + 1; i < store->count; i++) {
        store->entries[i - 1].key = store->entries[i].key;
        store->entries[i - 1].val = store->entries[i].val;
    }
    store->entries[store->count-1].key = NULL;
    store->entries[store->count-1].val = NULL;
    store->count--;
    return 0;
};
