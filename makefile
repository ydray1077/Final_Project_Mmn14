# Compiler to use
CC = gcc

# Compilation flags:
# -Wall     : show common warnings
# -ansi     : enforce ANSI C90 standard
# -pedantic : be strict about the C standard
# -g        : include debug information
CFLAGS = -Wall -ansi -pedantic -g

# Base name of the executable (without .exe)
TARGET = Maman_14

# Detect Windows vs Linux and set platform-specific values once
ifeq ($(OS),Windows_NT)
	RM = del /Q /F
	EXE = .exe
	# Suffix appended to the remove command to silence missing-file errors
	RM_SILENCE = 2>NUL
else
	RM = rm -f
	EXE =
	RM_SILENCE =
endif

# Source files of the project
SRC = maman_14.c pre_assembler.c utils.c macro_queues.c symbol_table.c instructions.c first_pass.c code_word.c external_refs.c second_pass.c output.c

# Object files (one .o file for each .c file)
OBJS = maman_14.o pre_assembler.o utils.o macro_queues.o symbol_table.o instructions.o first_pass.o code_word.o external_refs.o second_pass.o output.o

# Default target: build the executable
all: $(TARGET)$(EXE)

# Link all object files into the final executable
$(TARGET)$(EXE): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)$(EXE)

# Compile Maman_14.c into maman_14.o
maman_14.o: Maman_14.c utils.h errors_messages.h pre_assembler.h first_pass.h second_pass.h external_refs.h symbol_table.h code_word.h output.h
	$(CC) $(CFLAGS) -c maman_14.c -o maman_14.o

# Compile pre_assembler.c into pre_assembler.o
pre_assembler.o: pre_assembler.c pre_assembler.h errors_messages.h macro_queues.h utils.h
	$(CC) $(CFLAGS) -c pre_assembler.c -o pre_assembler.o

# Compile utils.c into utils.o
utils.o: utils.c utils.h errors_messages.h first_pass.h
	$(CC) $(CFLAGS) -c utils.c -o utils.o

# Compile macro_queues.c into macro_queues.o
macro_queues.o: macro_queues.c macro_queues.h
	$(CC) $(CFLAGS) -c macro_queues.c -o macro_queues.o

# Compile symbol_table.c into symbol_table.o
symbol_table.o: symbol_table.c symbol_table.h
	$(CC) $(CFLAGS) -c symbol_table.c -o symbol_table.o

# Compile code_word.c into code_word.o
code_word.o: code_word.c code_word.h
	$(CC) $(CFLAGS) -c code_word.c -o code_word.o

# Compile instructions.c into instructions.o
instructions.o: instructions.c instructions.h
	$(CC) $(CFLAGS) -c instructions.c -o instructions.o

# Compile first_pass.c into first_pass.o
first_pass.o: first_pass.c first_pass.h symbol_table.h errors_messages.h utils.h instructions.h code_word.h
	$(CC) $(CFLAGS) -c first_pass.c -o first_pass.o

# Compile external_refs.c into external_refs.o
external_refs.o: external_refs.c external_refs.h
	$(CC) $(CFLAGS) -c external_refs.c -o external_refs.o

# Compile second_pass.c into second_pass.o
second_pass.o: second_pass.c second_pass.h symbol_table.h external_refs.h code_word.h first_pass.h errors_messages.h utils.h instructions.h
	$(CC) $(CFLAGS) -c second_pass.c -o second_pass.o

# Compile output.c into output.o
output.o: output.c output.h symbol_table.h external_refs.h code_word.h first_pass.h
	$(CC) $(CFLAGS) -c output.c -o output.o


# Clean build artifacts (object files and executable)
clean:
	$(RM) $(OBJS) $(TARGET)$(EXE) $(RM_SILENCE)

# Tell make these targets are not real files
.PHONY: all clean
