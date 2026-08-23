CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c11
TARGET = posh
SRCS = main.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean
