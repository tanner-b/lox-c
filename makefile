CC := gcc
CFLAGS := -Wall -Wextra -Wpedantic -Wswitch -std=c11
TARGET := jlox
SRCS := main.c token.c lexer.c
OBJS := $(SRCS:.c=.o)

.PHONY: build clean

build: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(TARGET) $(OBJS)
