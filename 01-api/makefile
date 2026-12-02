CC = gcc
CFLAGS ?= -std=c17 -Wall -Wextra -Wpedantic -g
LDLIBS = -lglut -lGL
HW ?= ejemplo
LIBS = chess.o figures.o 
.PHONY: all clean clean-objects test headless objects
all: $(HW)
objects: $(LIBS)
$(HW): $(HW).o main.o $(LIBS)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@
%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@
main.o: main.c chess.h
figures.o: figures.c figures.h
ifneq ($(wildcard chess.c),)
chess.o: chess.c chess.h 
endif

$(HW).o: $(HW).c chess.h figures.h $(wildcard solution_helpers.h) 
test: $(LIBS)
	$(CC) $(CPPFLAGS) $(CFLAGS) -I. tests/test_chess.c $(LIBS) $(LDFLAGS) -o test_chess
	./test_chess

headless: $(LIBS) $(HW).o
	$(CC) $(CPPFLAGS) $(CFLAGS) -I. tests/headless.c $(HW).o $(LIBS) $(LDFLAGS) -o headless
	./headless
clean:
	rm -f main.o figures.o ejemplo.o prob[0-9][0-9].o ejemplo prob[0-9][0-9] test_chess test_gc headless
clean-objects: clean
	@for f in chess ; do if test -f "$$f.c"; then rm -f "$$f.o"; fi; done
