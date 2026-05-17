#ifndef MAMAN_14_SECOND_PASS_H
#define MAMAN_14_SECOND_PASS_H

#include "symbol_table.h"
#include "external_refs.h"
#include "code_word.h"


/* run the second pass on the given .am file - assumes first pass has built the symbol table. */
/* the second pass does 3 jobs: */
/*   1. mark symbols listed in .entry directives as SYM_ENTRY. */
/*   2. for every label operand, resolve its value and ARE letter and patch codeImage. */
/*   3. record every use of an external symbol in externalRefs. */
/* filename     - path to the .am file (with .am extension). */
/* symTable     - head of the symbol table built by first pass (modified for entry marking). */
/* ic           - the final IC value at end of first pass. */
/* codeImage    - the code image; operand words for labels are patched here. */
/* externalRefs - pointer to the head of the external refs list, filled as needed. */
/* return 1 on success, 0 if any error was found. errors are printed to stdout. */
int run_second_pass(const char *filename, SymbolNode *symTable, const int ic,
                    CodeWord codeImage[], ExternalRef **externalRefs);
#endif /* MAMAN_14_SECOND_PASS_H */