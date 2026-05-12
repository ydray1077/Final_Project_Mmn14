#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "second_pass.h"
#include "first_pass.h"
#include "errors_messages.h"
#include "utils.h"

/* TODO : .entry directive
 * TODO : resolve operands of type label and update codeImage + externalRefs
 */

int run_second_pass(const char *filename, const SymbolNode *symTable, const int ic,
                    CodeWord codeImage[], ExternalRef **externalRefs) {
    char line[MAX_LINE_LENGTH];
    int lineNumber = 0;
    const int errorsFound = 0;
    const int currentInstructionAddress = INITIAL_IC;

    (void)symTable;
    (void)ic;
    (void)codeImage;
    (void)externalRefs;
    (void)currentInstructionAddress;

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: cannot open file %s for second pass.\n", filename);
        return 0;
    }

    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        lineNumber++;

        /* skip empty lines and comments */
        if (is_empty_or_comment(line)) {
            continue;
        }

        /* TODO : parse the line and call .entry handler or operand resolver */
    }

    fclose(file);
    return errorsFound ? 0 : 1;
}