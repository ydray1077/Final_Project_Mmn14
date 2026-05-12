#ifndef MAMAN_14_FIRST_PASS_H
#define MAMAN_14_FIRST_PASS_H

#include "symbol_table.h"
#include "code_word.h"

/* Initial value of the Instruction Counter, as required  */
#define INITIAL_IC 100

/* Total memory size of the machine */
#define MEMORY_SIZE 4096

/* Maximum line length is 80 characters; +1 for newline, +1 for null terminator */
#define MAX_LINE_LENGTH 82

/* Maximum label length is 31 characters; +1 for null terminator */
#define MAX_LABEL_LENGTH 32


 /* Performs the first pass over the given .am source file.
 *
 * Inputs:
 *   filename   - path to the .am file (without extension handling here)
 *   sym_table  - pointer to the head of the symbol table linked list
 *   IC         - pointer to the instruction counter (initialized inside)
 *   DC         - pointer to the data counter (initialized inside)
 *   codeImage  - array that will be filled with encoded instruction words
 *   dataImage - array that will be filled with encoded data values
 *
 * Return 1 if sucess, 0 if failed. error causes will be printed.
 */
int run_first_pass(const char *filename, SymbolNode **sym_table, int *IC, int *DC, CodeWord codeImage[], int dataImage[] );

#endif /* MAMAN_14_FIRST_PASS_H */