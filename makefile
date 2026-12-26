CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -Werror -fPIC
LDFLAGS = -shared -L.
LDLIBS = -llinked-list

.PHONY: all clean

all: libgrades.so

libgrades.so: grades.o liblinked-list.so
	$(CC) $(LDFLAGS) -o $@ grades.o $(LDLIBS)

grades.o: grades.c grades.h linked-list.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f grades.o libgrades.so