#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "second_pass.h"
#include "first_pass.h"
#include "errors_messages.h"
#include "utils.h"

/* TODO 5.ה: resolve operands of type label and update codeImage + externalRefs */

/* print second pass error with line number */
static void print_second_pass_errors(const int lineNumber, const int errorCode,
                                     const char *extra) {
    printf("Error in line %d: ", lineNumber);
    switch (errorCode) {
        case ENTRY_SYMBOL_NOT_FOUND:
            printf(".entry refers to undefined symbol '%s'.\n", extra);
            break;
        case ENTRY_ON_EXTERNAL:
            printf("symbol '%s' is declared both .extern and .entry.\n", extra);
            break;
        case ENTRY_NO_OPERAND:
            printf(".entry directive without operand label.\n");
            break;
        default:
            printf("Unknown second pass error.\n");
    }
}

/* read the next word from line at position *pos.
 * stop on whitespace, ':' or end of string. advance *pos past the word.
 * return the length of the word that was read.
 */
static int read_word(const char *line, int *pos, char *out, const int maxLen) {
    int j = 0;
    while (!isspace(line[*pos]) && line[*pos] != '\0' && line[*pos] != ':') {
        if (j < maxLen - 1) {
            out[j] = line[*pos];
            j++;
        }
        (*pos)++;
    }
    out[j] = '\0';
    return j;
}

/* mark a symbol in the table as SYM_ENTRY.
 * silently ignore if the symbol is already entry (repeat is not error).
 * print error if symbol is not in table or if it is .extern.
 */
static void mark_symbol_as_entry(SymbolNode *symTable, const char *operandLabel,
                                 const int lineNumber, int *errorsFound) {
    SymbolNode *foundSymbol = find_symbol(symTable, operandLabel);

    if (foundSymbol == NULL) {
        print_second_pass_errors(lineNumber, ENTRY_SYMBOL_NOT_FOUND, operandLabel);
        *errorsFound = 1;
        return;
    }

    if (foundSymbol->type == SYM_EXTERNAL) {
        print_second_pass_errors(lineNumber, ENTRY_ON_EXTERNAL, operandLabel);
        *errorsFound = 1;
        return;
    }

    /* if already entry - silent ignore. spec says repeat is not an error. */
    if (foundSymbol->type == SYM_ENTRY) {
        return;
    }

    foundSymbol->type = SYM_ENTRY;
}

/* handle a .entry directive line. read the operand label and mark
 * the symbol in the table as SYM_ENTRY.
 */
static void handle_entry_directive(const char *line, int *pos,
                                   SymbolNode *symTable, const int lineNumber,
                                   int *errorsFound) {
    char operandLabel[MAX_LABEL_LENGTH] = {0};
    int len;

    while (isspace(line[*pos])) (*pos)++;
    len = read_word(line, pos, operandLabel, MAX_LABEL_LENGTH);

    if (len == 0) {
        print_second_pass_errors(lineNumber, ENTRY_NO_OPERAND, NULL);
        *errorsFound = 1;
        return;
    }

    mark_symbol_as_entry(symTable, operandLabel, lineNumber, errorsFound);
}

int run_second_pass(const char *filename, SymbolNode *symTable, const int ic,
                    CodeWord codeImage[], ExternalRef **externalRefs) {
    char line[MAX_LINE_LENGTH];
    int lineNumber = 0;
    int errorsFound = 0;
    int currentInstructionAddress = INITIAL_IC;
    FILE *file;

    (void)ic;
    (void)codeImage;
    (void)externalRefs;
    (void)currentInstructionAddress;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: cannot open file %s for second pass.\n", filename);
        return 0;
    }

    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        int i = 0;
        char firstWord[MAX_LINE_LENGTH] = {0};
        char command[MAX_LINE_LENGTH] = {0};

        lineNumber++;

        if (is_empty_or_comment(line)) {
            continue;
        }

        /* skip leading whitespace */
        while (isspace(line[i])) i++;

        /* read the first word - it could be a label or a command */
        read_word(line, &i, firstWord, MAX_LINE_LENGTH);

        /* if next char is ':' - the first word was a label. skip it and read the real command word after it. */
        if (line[i] == ':') {
            i++;
            while (isspace(line[i])) i++;
            read_word(line, &i, command, MAX_LINE_LENGTH);
        } else {
            strcpy(command, firstWord);
        }

        /* handle .entry directive. other directives (.extern/.data/.string)
         * are no-op in second pass - they were already handled in first pass.
         * instructions with operands are handled in 5.ה.
         */
        if (strcmp(command, ".entry") == 0) {
            handle_entry_directive(line, &i, symTable, lineNumber, &errorsFound);
        }

        /* TODO 5.ה: handle instructions and resolve label operands */
    }

    fclose(file);
    return errorsFound ? 0 : 1;
}