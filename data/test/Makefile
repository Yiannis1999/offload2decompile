CC = gcc
CFLAGS = -s
LDFLAGS = -lm
SRCS = $(wildcard src/*.c)
TARGETS = $(patsubst src/%.c,bin/%,$(SRCS))

all: bin $(TARGETS)

bin:
	mkdir -p bin

bin/%: src/%.c
	$(CC) $(CFLAGS) $< -o $@ $(LDFLAGS)

clean:
	$(RM) -r bin
