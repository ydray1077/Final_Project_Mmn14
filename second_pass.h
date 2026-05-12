#ifndef MAMAN_14_SECOND_PASS_H
#define MAMAN_14_SECOND_PASS_H

#include "symbol_table.h"
#include "external_refs.h"
#include "code_word.h"

/* run the second pass over the .am file - after the first pass already
 * build the symbol table.
 *
 * the second pass objective:
 *   1. find .entry lines and mark the symbol in the table as SYM_ENTRY.
 *   2. for every operand of type label - find the address in the symbol
 *      table, put it inside codeImage[address].value, and set the are
 *      letter to 'R' (local) or 'E' (external).
 *   3. for every use of external symbol - add a record to the
 *      externalRefs list (for writing .ext later).
 *
 * inputs:
 *   filename     - full path to the .am file (with the .am at the end)
 *   symTable     - the head of the symbol table from first pass
 *   ic           - the final IC value at the end of first pass
 *   codeImage    - the code image array, will be updated in place
 *   externalRefs - pointer to the head of external refs list, will be
 *                  filled when needed
 *
 * return 1 if success, 0 if any error was found. errors print to stdout.
 */
int run_second_pass(const char *filename, const SymbolNode *symTable, const int ic,
                    CodeWord codeImage[], ExternalRef **externalRefs);

#endif /* MAMAN_14_SECOND_PASS_H */