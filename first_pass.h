#ifndef MAMAN_14_FIRST_PASS_H
#define MAMAN_14_FIRST_PASS_H

#include "symbol_table.h"

#define INITIAL_IC 100
#define MAX_LINE_LENGTH 82
#define MAX_LABEL_LENGTH 32


/* make the first pass on the .am file
 * return 1 if sucess, 0 if failed. error causes will be printed
 */
int run_first_pass(const char *filename, SymbolNode **sym_table, int *IC, int *DC);

#endif