CC = gcc
CFLAGS = -g -Wall -std=c99
CCLINK = gcc
OBJS = main.o stack.o student.o
EXEC = prog.exe
RM = rm -rf

#linking:
$(EXEC) : $(OBJS)
	$(CCLINK) $(OBJS) -o $(EXEC)

#compile main:
main.o : main.c stack.h student.h common.h
	$(CC) $(CFLAGS) -c main.c

#compile stack:
stack.o : stack.c stack.h common.h
	$(CC) $(CFLAGS) -c stack.c

#compile student:
student.o : student.c student.h stack.h common.h
	$(CC) $(CFLAGS) -c student.c

#clean files:
clean :
	$(RM) *.o *.exe