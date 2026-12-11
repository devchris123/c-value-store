#ifndef KEY_VAL_H
#define KEY_VAL_H

#include <stddef.h>

#define STORE_SIZE 64

struct Entry {
    char *key;
    char *val;
};

struct Store {
    struct Entry entries[STORE_SIZE];
    size_t count;
};

int init(struct Store *store);

/* put stores a key value pair. key and value must point to valid
 * null-terminated strings. Returns -1 on error, 0 on success.
 */
int put(struct Store *store, char *key, char *val);

/* get retrieves a value from a key. It store the value inside the val pointer.
 * key must point to valid null-terminated string.
 * Returns -1 on error, 0 on success.
 */
int get(struct Store *store, char *key, char **val);

/* del deletes a key value pair. key must point to valid null-terminated
 * string. Returns -1 on error, 0 on success.
 */
int del(struct Store *store, char *key);

#endif