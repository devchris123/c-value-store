# In-memory kvue store

This first version stores null-terminated C strings as keys and values. CLI, persistence, and thread safety are out of scope.

- [ ] Add `kv.h` for `put`, `get`, `delete`, and store initialization and cleanup. Document what happens when a key is missing or allocation fails, and how long a value returned by `get` stays valid.
- [ ] Implement the store in `kv.c`. Copy keys and values into store-owned memory, replace values on duplicate `put`, and free allocations on `delete` and cleanup.
- [ ] Add tests for inserting and retrieving strings, overwriting an existing key, deleting an existing key, getting and deleting missing keys, and storing empty strings. Verify that modifying the caller’s input buffers after `put` leaves the stored strings intact.
- [ ] Add a `make test` target and run it.
