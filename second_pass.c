#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "second_pass.h"
#include "first_pass.h"
#include "errors_messages.h"
#include "utils.h"
#include "instructions.h"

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
        case SYMBOL_NOT_FOUND_IN_OPERAND:
            printf("operand label '%s' is not defined.\n", extra);
            break;
        case RELATIVE_ON_EXTERNAL:
            printf("relative addressing (%%) is not allowed on external symbol '%s'.\n", extra);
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

/* read one operand from line at *pos. stop on whitespace, ',' or end.
 * advance *pos past the operand. return the length of the operand.
 */
static int read_operand(const char *line, int *pos, char *out, const int maxLen) {
    int j = 0;
    while (line[*pos] != '\0' && line[*pos] != ',' && !isspace(line[*pos])) {
        if (j < maxLen - 1) {
            out[j] = line[*pos];
            j++;
        }
        (*pos)++;
    }
    out[j] = '\0';
    return j;
}

/* resolve one label operand: find the symbol in the table and write to
 * codeImage[operandAddress] the value and ARE letter.
 * for external symbols on direct - also add to external refs list.
 * for relative addressing - calculate the distance from operand to target.
 * instructionAddress is the address of the first word of the instruction
 * (PC), used for the relative formula target - (PC + 1).
 */
static void resolve_label_operand(const char *labelName, const int mode,
                                  const int operandAddress, const int instructionAddress,
                                  SymbolNode *symTable, CodeWord codeImage[],
                                  ExternalRef **externalRefs,
                                  const int lineNumber, int *errorsFound) {
    SymbolNode *foundSymbol = find_symbol(symTable, labelName);
    int distance;

    if (foundSymbol == NULL) {
        print_second_pass_errors(lineNumber, SYMBOL_NOT_FOUND_IN_OPERAND, labelName);
        *errorsFound = 1;
        return;
    }

    if (mode == MODE_RELATIVE) {
        /* relative is allowed only on local symbols */
        if (foundSymbol->type == SYM_EXTERNAL) {
            print_second_pass_errors(lineNumber, RELATIVE_ON_EXTERNAL, labelName);
            *errorsFound = 1;
            return;
        }
        /* distance from target back to operand word: target - (PC + 1) */
        distance = foundSymbol->value - (instructionAddress + 1);
        codeImage[operandAddress].value = distance & 0xFFF;
        codeImage[operandAddress].are   = 'A';
    } else {
        /* MODE_DIRECT - put the absolute address */
        if (foundSymbol->type == SYM_EXTERNAL) {
            codeImage[operandAddress].value = 0;
            codeImage[operandAddress].are   = 'E';
            add_external_ref(externalRefs, labelName, operandAddress);
        } else {
            codeImage[operandAddress].value = foundSymbol->value;
            codeImage[operandAddress].are   = 'R';
        }
    }
}

/* handle one instruction line in second pass. read the operands,
 * find addressing modes, and for any operand of type label - resolve
 * the value and update codeImage + externalRefs.
 */
static void resolve_instruction_operands(const char *line, int *pos,
                                         const char *command,
                                         SymbolNode *symTable,
                                         int *currentInstructionAddress,
                                         CodeWord codeImage[],
                                         ExternalRef **externalRefs,
                                         const int lineNumber, int *errorsFound) {
    const commandDef *cmd;
    char op1[MAX_LABEL_LENGTH] = {0};
    char op2[MAX_LABEL_LENGTH] = {0};
    int opCount = 0;
    int srcMode = 0;
    int destMode = 0;
    int op1Mode;
    int instructionAddr = *currentInstructionAddress;

    cmd = get_command(command);
    if (cmd == NULL) {
        /* unknown command - first pass should have caught this. just bail. */
        return;
    }

    /* read op1 if there is one */
    while (isspace(line[*pos])) (*pos)++;
    if (line[*pos] != '\0' && line[*pos] != '\n') {
        read_operand(line, pos, op1, MAX_LABEL_LENGTH);
        if (op1[0] != '\0') opCount = 1;

        /* skip the optional comma and whitespace */
        while (isspace(line[*pos])) (*pos)++;
        if (line[*pos] == ',') (*pos)++;
        while (isspace(line[*pos])) (*pos)++;

        /* read op2 if there is one */
        if (line[*pos] != '\0' && line[*pos] != '\n') {
            read_operand(line, pos, op2, MAX_LABEL_LENGTH);
            if (op2[0] != '\0') opCount = 2;
        }
    }

    /* find the addressing modes - same logic as first pass */
    if (opCount == 2) {
        srcMode = determine_addressing_mode(op1);
        destMode = determine_addressing_mode(op2);
    } else if (opCount == 1) {
        destMode = determine_addressing_mode(op1);
    }

    /* resolve op1 if it is a label - strip '%' prefix for relative before lookup. */
    if (opCount >= 1) {
        op1Mode = (opCount == 2) ? srcMode : destMode;
        if (op1Mode == MODE_DIRECT || op1Mode == MODE_RELATIVE) {
            const char *op1Name = (op1Mode == MODE_RELATIVE) ? op1 + 1 : op1;
            resolve_label_operand(op1Name, op1Mode,
                                  instructionAddr + 1, instructionAddr,
                                  symTable, codeImage, externalRefs,
                                  lineNumber, errorsFound);
        }
    }

    /* resolve op2 if it is a label - same '%' strip rule. */
    if (opCount == 2 && (destMode == MODE_DIRECT || destMode == MODE_RELATIVE)) {
        const char *op2Name = (destMode == MODE_RELATIVE) ? op2 + 1 : op2;
        resolve_label_operand(op2Name, destMode,
                              instructionAddr + 2, instructionAddr,
                              symTable, codeImage, externalRefs,
                              lineNumber, errorsFound);
    }

    /* advance to the start address of the next instruction */
    *currentInstructionAddress = instructionAddr + 1 + opCount;
}

int run_second_pass(const char *filename, SymbolNode *symTable, const int ic,
                    CodeWord codeImage[], ExternalRef **externalRefs) {
    char line[MAX_LINE_LENGTH];
    int lineNumber = 0;
    int errorsFound = 0;
    int currentInstructionAddress = INITIAL_IC;
    FILE *file;

    (void)ic;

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

        /* directives:
         *   .entry  -> mark symbol as entry in the table
         *   .extern / .data / .string -> no-op (already done in first pass)
         * everything else is an instruction - resolve label operands.
         */
        if (strcmp(command, ".entry") == 0) {
            handle_entry_directive(line, &i, symTable, lineNumber, &errorsFound);
        } else if (strcmp(command, ".extern") == 0 ||
                   strcmp(command, ".data") == 0 ||
                   strcmp(command, ".string") == 0) {
            /* nothing to do in second pass */
                   } else if (command[0] != '\0') {
                       resolve_instruction_operands(line, &i, command,
                                                    symTable, &currentInstructionAddress,
                                                    codeImage, externalRefs,
                                                    lineNumber, &errorsFound);
                   }
    }

    fclose(file);
    return errorsFound ? 0 : 1;
}