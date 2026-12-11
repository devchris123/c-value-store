CC ?= cc
CFLAGS ?= -Wall -Wextra
TEST_CFLAGS ?= -g -fsanitize=address,undefined -fno-omit-frame-pointer

c-value-store: main.c
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -o $@ $< $(LDLIBS)

.PHONY: clean
clean:
	$(RM) c-value-store


.PHONY: test
test: kv_test
	./kv_test

kv_test: kv_test.c kv.c kv.h Makefile
	$(CC) $(CPPFLAGS) $(CFLAGS) $(TEST_CFLAGS) $(LDFLAGS) -o $@ $(filter %.c, $^) $(LDLIBS)
