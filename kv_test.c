#include "kv.h"
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

struct Store create_store() {
    struct Store store = {0};
    init(&store);
    return store;
}

static void check_put_overwrites_value(char *original, char *replacement) {
    struct Store store = create_store();
    char *key = "key";

    int res_put0 = put(&store, key, original);
    assert(res_put0 == 0);
    int res_put1 = put(&store, key, replacement);
    assert(res_put1 == 0);
    assert(store.count == 1);

    char *val = NULL;
    int res_get = get(&store, key, &val);
    assert(res_get == 0);
    assert(val != NULL);
    assert(strcmp(val, replacement) == 0);

    int res_del = del(&store, key);
    assert(res_del == 0);
}

void fill_store(struct Store *store) {
    char key[6];
    char val[6];
    int res_put = 0;
    for (int i = 0; i < STORE_SIZE; i++) {
        snprintf(key, sizeof key, "key%i", i);
        snprintf(val, sizeof val, "val%i", i);
        res_put = put(store, key, val);
        assert(res_put == 0);
    }
}

static void check_put(struct Store *store, char *key, char *value) {
    int result = put(store, key, value);
    assert(result == 0);
}

static void check_get(struct Store *store, char *key, const char *expected) {
    char *value = NULL;
    int result = get(store, key, &value);
    assert(result == 0);
    assert(value != NULL);
    assert(strcmp(value, expected) == 0);
}

static void check_missing(struct Store *store, char *key) {
    char sentinel;
    char *value = &sentinel;
    int result = get(store, key, &value);
    assert(result == 0);
    assert(value == NULL);
}

static void check_delete(struct Store *store, char *key) {
    int result = del(store, key);
    assert(result == 0);
}

void test_success() {
    struct Store store = create_store();
    char *key = "key";
    char *val = "val";

    int res_put = put(&store, key, val);
    assert(res_put == 0);
    char *new_val0;
    int res_get0 = get(&store, key, &new_val0);
    assert(res_get0 == 0);
    assert(new_val0 != NULL);
    assert(strcmp(new_val0, val) == 0);
    int res_del = del(&store, key);
    assert(res_del == 0);
    char *new_val1;
    int res_get1 = get(&store, key, &new_val1);
    assert(res_get1 == 0);
    assert(new_val1 == NULL);
}

void test_get_missing_key(void) {
    struct Store store = create_store();
    char *key = "key";
    char *val;

    int res = get(&store, key, &val);
    assert(res == 0);
    assert(val == NULL);
}

void test_put_overwrites_existing_value(void) {
    check_put_overwrites_value("value0", "value1");
}

void test_put_overwrites_with_shorter_value(void) {
    check_put_overwrites_value("value0", "hi");
}

void test_put_overwrites_with_longer_value(void) {
    check_put_overwrites_value("hi", "a longer value");
}

void test_put_overwrites_with_empty_value(void) {
    check_put_overwrites_value("hi", "");
}

void test_delete_missing_key(void) {
    struct Store store = create_store();

    int res_del = del(&store, "notexist");
    assert(res_del == 0);
}

void test_put_until_full(void) {
    /* Check that a new key is rejected at capacity and an existing key can
     * still be updated. */
    struct Store store = create_store();
    fill_store(&store);
    int res_put = 0;
    res_put = put(&store, "overflowkey", "overflowval");
    assert(res_put == -1);
    res_put = put(&store, "key0", "newval");
    assert(res_put == 0);
    char *new_val;
    int res_get = get(&store, "key0", &new_val);
    assert(res_get == 0);
    assert(strcmp(new_val, "newval") == 0);
}

void test_put_after_delete_from_full_store(void) {
    struct Store store = create_store();
    fill_store(&store);
    check_delete(&store, "key0");
    assert(store.count == STORE_SIZE - 1);
    check_missing(&store, "key0");

    check_put(&store, "replacement", "newvaldelete");
    assert(store.count == STORE_SIZE);
    check_get(&store, "replacement", "newvaldelete");
}

void test_delete_middle_entry(void) {
    struct Store store = create_store();
    check_put(&store, "a", "apple");
    check_put(&store, "b", "banana");
    check_put(&store, "c", "cherry");

    check_delete(&store, "b");
    assert(store.count == 2);
    check_missing(&store, "b");
    check_get(&store, "a", "apple");
    check_get(&store, "c", "cherry");
    check_delete(&store, "a");
    check_delete(&store, "c");
}

void test_put_copies_key_and_value(void) {
    struct Store store = create_store();
    char key[] = "color";
    char value[] = "blue";
    check_put(&store, key, value);

    key[0] = 'C';
    value[0] = 'B';
    check_get(&store, "color", "blue");
    check_missing(&store, key);
    check_delete(&store, "color");
}

void test_empty_key_and_value(void) {
    struct Store store = create_store();
    check_put(&store, "", "empty key");
    check_put(&store, "empty value", "");

    check_get(&store, "", "empty key");
    check_get(&store, "empty value", "");
    check_delete(&store, "");
    check_delete(&store, "empty value");
}

int main(void) {
    test_success();
    test_get_missing_key();
    test_put_overwrites_existing_value();
    test_put_overwrites_with_shorter_value();
    test_put_overwrites_with_empty_value();
    test_put_overwrites_with_longer_value();
    test_delete_missing_key();
    test_put_until_full();
    test_put_after_delete_from_full_store();
    test_delete_middle_entry();
    test_put_copies_key_and_value();
    test_empty_key_and_value();
}
