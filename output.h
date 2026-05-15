#ifndef MAMAN_14_OUTPUT_H
#define MAMAN_14_OUTPUT_H

#include "symbol_table.h"
#include "external_refs.h"
#include "code_word.h"


/* write all the output files: .ob, .ent, .ext. return 1 if ok, 0 if not. */
int write_output_files(const char *baseFilename, SymbolNode *symTable,
                       CodeWord codeImage[], const int ic,
                       int dataImage[], const int dc,
                       ExternalRef *externalRefs);

#endif /* MAMAN_14_OUTPUT_H */