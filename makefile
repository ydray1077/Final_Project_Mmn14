CC = gcc
CFLAGS = -Wall -ansi -pedantic -g

TARGET = maman14
OBJS = maman_14.o utils.o pre_assembler.o  macro_queues.o

ifeq ($(OS), Windows_NT)
	RM = del/Q
	EXE =  .exe
else
	RM = rm -f
	EXE =
endif

all: $(TARGET)

$(TARGET): $(OBJS)
		$(CC) $(CFLAGS) -c maman_14.c -o maman_14.o

utils.o: utils.c utils.h
		$(CC) $(CFLAGS) -c utils.c -o utils.o

pre_assembler.o: pre_assembler.c pre_assembler.h
		$(CC) $(CFLAGS) -c pre_assembler.c -o pre_assembler.o

macro_queues.o: macro_queues.c macro_queues.h
		$(CC) $(CFLAGS) -c macro_queues.c -o macro_queues.o


clean:
		$(RM) $(TARGET)$(EXE) $(OBJS)