CC = gcc
CFLAGS = -fmerge-constants -Wl,--unique=.rodata*
LDFLAGS = -lm

test:
	$(CC) $(CFLAGS) test.c $(LDFLAGS)
