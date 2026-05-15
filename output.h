#ifndef MAMAN_14_OUTPUT_H
#define MAMAN_14_OUTPUT_H

#include "symbol_table.h"
#include "external_refs.h"
#include "code_word.h"


/* write the output files for one source file:
 *   <baseFilename>.ob  - the machine code (always written if no errors)
 *   <baseFilename>.ent - the entry symbols (only if any)
 *   <baseFilename>.ext - the external refs (only if any)
 *
 * inputs:
 *   baseFilename - the original file name without extension
 *   symTable     - the symbol table after second pass
 *   codeImage    - the code image (used from INITIAL_IC up to ic-1)
 *   ic           - the final IC value at end of first pass
 *   dataImage    - the data image (used from 0 up to dc-1)
 *   dc           - the final DC value at end of first pass
 *   externalRefs - head of the external refs list
 *
 * return 1 on success, 0 if any file write failed. errors print to stdout.
 */
int write_output_files(const char *baseFilename, SymbolNode *symTable,
                       CodeWord codeImage[], const int ic,
                       int dataImage[], const int dc,
                       ExternalRef *externalRefs);

#endif /* MAMAN_14_OUTPUT_H */