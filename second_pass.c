#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "second_pass.h"
#include "first_pass.h"
#include "errors_messages.h"
#include "utils.h"
#include "instructions.h"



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

/* read next token from line at *pos. stops on whitespace, end of string, or any char in stopChars. */
static int read_token(const char *line, int *pos, char *out, const int maxLen, const char *stopChars) {
    int outIndex = 0;          /* write position in the output buffer. */

    /* copy chars one by one until we hit a stop condition. extras past maxLen are dropped silently. */
    while (line[*pos] != '\0' && !isspace(line[*pos]) && strchr(stopChars, line[*pos]) == NULL) {
        if (outIndex < maxLen - 1) {
            out[outIndex] = line[*pos];
            outIndex++;
        }
        (*pos)++;
    }
    out[outIndex] = '\0';
    return outIndex;
}

/* handle a .entry line - read the operand and mark the symbol as entry in the table. */
/* error if symbol is not found or is .extern. silent if it is already entry. */
static void handle_entry_directive(const char *line, int *pos,
                                   SymbolNode *symTable, const int lineNumber,
                                   int *errorsFound) {
    char operandLabel[MAX_LABEL_LENGTH] = {0};
    int len;
    SymbolNode *foundSymbol;

    while (isspace(line[*pos])) (*pos)++;
    len = read_token(line, pos, operandLabel, MAX_LABEL_LENGTH, ":");

    if (len == 0) {
        print_second_pass_errors(lineNumber, ENTRY_NO_OPERAND, NULL);
        *errorsFound = 1;
        return;
    }

    foundSymbol = find_symbol(symTable, operandLabel);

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

    /* if already entry - silent ignore. the spec says repeat is not an error. */
    if (foundSymbol->type == SYM_ENTRY) {
        return;
    }

    foundSymbol->type = SYM_ENTRY;
}

/* resolve one label operand and write value + ARE to codeImage. */
/* external on direct also goes to externalRefs. relative uses target - (PC+1). */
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

/* handle one instruction - read operands, resolve labels, advance the address. */
static void resolve_instruction_operands(const char *line, int *pos,
                                         const char *command,
                                         SymbolNode *symTable,
                                         int *currentInstructionAddress,
                                         CodeWord codeImage[],
                                         ExternalRef **externalRefs,
                                         const int lineNumber, int *errorsFound) {
    const commandDef *cmd;                              /* pointer to the command definition from the commands table. */
    char op1[MAX_LABEL_LENGTH] = {0};                   /* the source operand string as written in source. */
    char op2[MAX_LABEL_LENGTH] = {0};                   /* the destination operand string as written in source. */
    int opCount = 0;                                    /* number of operands found on this line (0, 1 or 2). */
    int srcMode = 0;                                    /* addressing mode of op1 when there are 2 operands. */
    int destMode = 0;                                   /* addressing mode of the destination operand. */
    int op1Mode;                                        /* the actual mode of op1 - srcMode if 2 ops, destMode if only 1. */
    int instructionAddr = *currentInstructionAddress;   /* snapshot of the start address before we advance. */

    cmd = get_command(command);
    if (cmd == NULL) {
        /* unknown command - first pass should have caught this. just bail. */
        return;
    }

    /* read op1 if there is one */
    while (isspace(line[*pos])) (*pos)++;
    if (line[*pos] != '\0' && line[*pos] != '\n') {
        read_token(line, pos, op1, MAX_LABEL_LENGTH, ",");
        if (op1[0] != '\0') opCount = 1;

        /* skip the optional comma and whitespace */
        while (isspace(line[*pos])) (*pos)++;
        if (line[*pos] == ',') (*pos)++;
        while (isspace(line[*pos])) (*pos)++;

        /* read op2 if there is one */
        if (line[*pos] != '\0' && line[*pos] != '\n') {
            read_token(line, pos, op2, MAX_LABEL_LENGTH, ",");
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
        if (opCount == 2) {
            op1Mode = srcMode;
        } else {
            op1Mode = destMode;
        }
        if (op1Mode == MODE_DIRECT || op1Mode == MODE_RELATIVE) {
            const char *op1Name;
            /* for relative mode the operand starts with '%' that is just the mode marker - skip it. */
            if (op1Mode == MODE_RELATIVE) {
                op1Name = op1 + 1;
            } else {
                op1Name = op1;
            }
            resolve_label_operand(op1Name, op1Mode,
                                  instructionAddr + 1, instructionAddr,
                                  symTable, codeImage, externalRefs,
                                  lineNumber, errorsFound);
        }
    }

    /* resolve op2 if it is a label - same '%' strip rule. */
    if (opCount == 2 && (destMode == MODE_DIRECT || destMode == MODE_RELATIVE)) {
        const char *op2Name;
        /* same '%' strip rule for op2 in relative mode. */
        if (destMode == MODE_RELATIVE) {
            op2Name = op2 + 1;
        } else {
            op2Name = op2;
        }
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
    char line[MAX_LINE_LENGTH];                  /* fgets buffer for one line of .am. */
    int lineNumber = 0;                          /* line counter for error messages, 1-based. */
    int errorsFound = 0;                         /* set to 1 if any error was found in this pass. */
    int currentInstructionAddress = INITIAL_IC;  /* address of the instruction being processed now. advances per instruction. */
    FILE *file;                                  /* the .am input file handle. */
    int lineIdx;                                 /* cursor position in the line buffer. */
    char firstWord[MAX_LINE_LENGTH];             /* the first word read from the line - label or command. */
    char command[MAX_LINE_LENGTH];               /* the command or directive name after the label if any. */

    (void)ic;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: cannot open file %s for second pass.\n", filename);
        return 0;
    }

    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        lineIdx = 0;
        memset(firstWord, 0, MAX_LINE_LENGTH);
        memset(command, 0, MAX_LINE_LENGTH);

        lineNumber++;

        if (is_empty_or_comment(line)) {
            continue;
        }

        /* skip leading whitespace */
        while (isspace(line[lineIdx])) lineIdx++;

        /* read the first word - it could be a label or a command */
        read_token(line, &lineIdx, firstWord, MAX_LINE_LENGTH, ":");

        /* if next char is ':' - the first word was a label. skip it and read the real command word after it. */
        if (line[lineIdx] == ':') {
            lineIdx++;
            while (isspace(line[lineIdx])) lineIdx++;
            read_token(line, &lineIdx, command, MAX_LINE_LENGTH, ":");
        } else {
            strcpy(command, firstWord);
        }

        /* directives:
         *   .entry  -> mark symbol as entry in the table
         *   .extern / .data / .string -> no-op (already done in first pass)
         * everything else is an instruction - resolve label operands.
         */
        if (strcmp(command, ".entry") == 0) {
            handle_entry_directive(line, &lineIdx, symTable, lineNumber, &errorsFound);
        } else if (strcmp(command, ".extern") == 0 ||
                   strcmp(command, ".data") == 0 ||
                   strcmp(command, ".string") == 0) {
            /* nothing to do in second pass */
        } else if (command[0] != '\0') {
            resolve_instruction_operands(line, &lineIdx, command,
                                         symTable, &currentInstructionAddress,
                                         codeImage, externalRefs,
                                         lineNumber, &errorsFound);
        }
    }

    fclose(file);
    return errorsFound ? 0 : 1;
}