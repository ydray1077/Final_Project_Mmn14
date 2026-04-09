# Compiler to use
CC = gcc

# Compilation flags:
# -Wall     : show common warnings
# -ansi     : enforce ANSI C90 standard
# -pedantic : be strict about the C standard
# -g        : include debug information
CFLAGS = -Wall -ansi -pedantic -g

# Base name of the executable (without .exe)
TARGET = maman14

# Executable extension (empty on Linux, .exe on Windows)
EXE =

# Source files of the project
SRC = maman_14.c pre_assembler.c utils.c macro_queues.c symbol_table.c instructions.c

# Object files (one .o file for each .c file)
OBJS = maman_14.o pre_assembler.o utils.o macro_queues.o symbol_table.o instructions.o

# Detect Windows vs Linux
ifeq ($(OS),Windows_NT)
	# Command to remove files on Windows
	RM = del /Q
	# Windows executables use .exe extension
	EXE = .exe
else
	# Command to remove files on Linux
	RM = rm -f
	# Linux executables have no extension
	EXE =
endif

# Default target: build the executable
all: $(TARGET)$(EXE)

# Link all object files into the final executable
$(TARGET)$(EXE): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)$(EXE)

# Compile maman_14.c into maman_14.o
maman_14.o: maman_14.c
	$(CC) $(CFLAGS) -c maman_14.c -o maman_14.o

# Compile pre_assembler.c into pre_assembler.o
# Recompile if the header file changes
pre_assembler.o: pre_assembler.c pre_assembler.h
	$(CC) $(CFLAGS) -c pre_assembler.c -o pre_assembler.o

# Compile utils.c into utils.o
# Recompile if the header file changes
utils.o: utils.c utils.h
	$(CC) $(CFLAGS) -c utils.c -o utils.o

# Compile macro_queues.c into macro_queues.o
# Recompile if the header file changes
macro_queues.o: macro_queues.c macro_queues.h
	$(CC) $(CFLAGS) -c macro_queues.c -o macro_queues.o

# Compile symbol_table.c into symbol_table.o
# Recompile if the header file changes
symbol_table.o: symbol_table.c symbol_table.h
	$(CC) $(CFLAGS) -c symbol_table.c -o symbol_table.o

# Compile instructions.c into instructions.o
# Recompile if the header file changes
instructions.o: instructions.c instructions.h
	$(CC) $(CFLAGS) -c instructions.c -o instructions.o

# Clean build artifacts (object files and executable)
clean:
		ifeq ($(OS),Windows_NT)
			# Suppress error messages if files do not exist
			$(RM) $(OBJS) $(TARGET)$(EXE) 2>NUL
		else
			$(RM) $(OBJS) $(TARGET)$(EXE)
		endif