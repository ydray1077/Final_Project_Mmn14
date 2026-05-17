/*
 * first_pass.h
 * Contains the declarations of constants, data structures, and function prototypes
 * required for the first pass phase of the assembler.
 */

#ifndef MAMAN_14_FIRST_PASS_H
#define MAMAN_14_FIRST_PASS_H

#include "symbol_table.h"
#include "code_word.h"

/* initial value of the Instruction Counter, as required by the booklet. */
#define INITIAL_IC 100

/* total memory size of the imaginary 12 bit machine (4096 cells). */
#define MEMORY_SIZE 4096

/* max line length is 80 chars; +1 for newline, +1 for null terminator. */
#define MAX_LINE_LENGTH 82

/* max label length is 31 chars; +1 for null terminator. */
#define MAX_LABEL_LENGTH 32


/*
 * run_first_pass
 * Runs the first pass on the given .am file.
 * Builds the symbol table, fills the code and data images, and tracks IC and DC.
 *
 * filename     - path to the .am file (with .am extension).
 * symboleTable - pointer to the head of the symbol table linked list.
 * IC, DC       - pointers to the instruction and data counters. initialized inside.
 * codeImage    - array filled with the encoded instruction words.
 * dataImage    - array filled with the data values from .data and .string.
 *
 * Returns 1 on success, 0 if any error was found. Error messages are printed to stdout.
 */
int run_first_pass(const char *filename, SymbolNode **symboleTable, int *IC, int *DC, CodeWord codeImage[], int dataImage[] );

#endif /* MAMAN_14_FIRST_PASS_H */