CC = gcc
CFLAGS ?= -std=c17 -Wall -Wextra -Wpedantic -g
.PHONY: all clean
all: diagnostico
diagnostico: diagnostico.o gc.o
	$(CC) $(LDFLAGS) $^ -o $@
diagnostico.o: diagnostico.c gc.h
gc.o: gc.c gc.h
clean:
	rm -f diagnostico diagnostico.o gc.o
