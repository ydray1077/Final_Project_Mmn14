#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "output.h"

/* TODO 6.ב: write the .ob file - header line + code section + data section. */
static int write_ob_file(const char *baseFilename, CodeWord codeImage[], const int ic,
                         int dataImage[], const int dc) {
    (void)baseFilename;
    (void)codeImage;
    (void)ic;
    (void)dataImage;
    (void)dc;
    return 1;
}

/* TODO 6.ג: write the .ent file - one line for every SYM_ENTRY in the table.
 * skip the file totally when there are no entries.
 */
static int write_ent_file(const char *baseFilename, SymbolNode *symTable) {
    (void)baseFilename;
    (void)symTable;
    return 1;
}

/* TODO 6.ד: write the .ext file - one line for every record in externalRefs.
 * skip the file totally when there are no externals.
 */
static int write_ext_file(const char *baseFilename, ExternalRef *externalRefs) {
    (void)baseFilename;
    (void)externalRefs;
    return 1;
}

int write_output_files(const char *baseFilename, SymbolNode *symTable,
                       CodeWord codeImage[], const int ic,
                       int dataImage[], const int dc,
                       ExternalRef *externalRefs) {
    int result = 1;

    if (!write_ob_file(baseFilename, codeImage, ic, dataImage, dc)) {
        result = 0;
    }
    if (!write_ent_file(baseFilename, symTable)) {
        result = 0;
    }
    if (!write_ext_file(baseFilename, externalRefs)) {
        result = 0;
    }

    return result;
}