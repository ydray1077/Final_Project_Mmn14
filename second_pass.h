#ifndef MAMAN_14_SECOND_PASS_H
#define MAMAN_14_SECOND_PASS_H

#include "symbol_table.h"
#include "external_refs.h"
#include "code_word.h"


/* run second pass on a .am file - mark entries, resolve labels, track externals. */
/* return 1 if ok, 0 if any error was found. errors are printed to stdout. */
int run_second_pass(const char *filename, SymbolNode *symTable, const int ic,
                    CodeWord codeImage[], ExternalRef **externalRefs);
#endif /* MAMAN_14_SECOND_PASS_H */