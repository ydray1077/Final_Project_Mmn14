CC = gcc
CFLAGS = -Wall -ansi -pedantic -g

TARGET = maman14
OBJS = maman_14.o utils.o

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

utils.0: utils.c utils.h
		$(CC) $(CFLAGS) -c utils.c -o utils.o

clean:
		$(RM) $(TARGET)$(EXE) $(OBJS)