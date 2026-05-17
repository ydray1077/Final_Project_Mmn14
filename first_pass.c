#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "first_pass.h"
#include "errors_messages.h"
#include "symbol_table.h"
#include "utils.h"
#include "instructions.h"

/* translate the number of the adressing method  for a clearier error message */
static const char* mode_name(const int mode) {
    switch (mode) {
        case MODE_IMMEDIATE: return "immediate (#)";
        case MODE_DIRECT:    return "direct (label)";
        case MODE_RELATIVE:  return "relative (%)";
        case MODE_REGISTER:  return "register (rN)";
        default:             return "unknown";
    }
}


/* function that print all the errors of the first pass */
void print_first_pass_errors(int lineNumber, int errorCode) {
    printf("Error in line %d: ", lineNumber);
    switch (errorCode) {
        case NAME_IS_EMPTY:
            printf("Label name is empty. \n");
            break;
        case NAME_NOT_START_WITH_LETTER:
            printf("Label name need to start with a letter. \n");
            break;
        case NAME_CONTAINS_INVALID_CHARS:
            printf("Label name contains invalid characters. \n");
            break;
        case NAME_IS_REGISTER:
            printf("Label name is a register. \n");
            break;
        case NAME_IS_COMMAND:
            printf("Label name is a command. \n");
            break;
        case NAME_IS_DIRECTIVE:
            printf("Label name is a directive. \n");
            break;
        case NAME_IS_MACRO_KEYWORD:
            printf("Label name is a macro keyword. \n");
            break;
        case LABEL_ALREADY_EXISTS:
            printf("Label name already exists. \n");
            break;
        case LABEL_TOO_LONG:
            printf("Label name too long and reach the maximum length of characters. \n");
            break;
        case INVALID_DATA_PARAMETERS:
            printf("Invalid syntax for .data or .string directive.\n");
            break;
        default:
            printf("Unknown syntax error code.\n");
    }
}

/* * Main function to parse code instructions and encode them into the memory image.
 * Handles label insertion, operand extraction, addressing mode determination,
 * and bitwise encoding of the instruction words.
 */
void parse_instruction(char *line, int *lineIndex, char *command, int isLabel, char *label,
                       int *IC, CodeWord codeImage[], SymbolNode **symboleTable,
                       int lineNumber, int *errorsFound) {

    const commandDef *cmd;                       /* pointer to the command definition from the commands table. */
    char op1[MAX_LABEL_LENGTH] = {0};            /* the source operand string as written in source. */
    char op2[MAX_LABEL_LENGTH] = {0};            /* the destination operand string as written in source. */
    int opCount = 0;                             /* number of operands found on this line (0, 1 or 2). */
    int operandIndex = 0;                        /* cursor position when writing into op1 / op2. */
    int srcMode = 0, destMode = 0;               /* addressing modes for source and destination. */
    int firstWord = 0;                           /* the encoded 12 bit value of the first instruction word. */
    char *currentOp;                             /* points to op1 or op2 in the operand encoding loop. */
    int currentMode;                             /* mode of currentOp in the operand encoding loop. */
    int opIndex;                                 /* loop index over the operands. */
    int regNum;                                  /* register number 0-7 when encoding a register operand. */


    /* find the command in the instructions table */
    cmd = get_command(command);
    if (cmd == NULL) {
        printf("Error in line %d: Unknown command '%s'\n", lineNumber, command);
        *errorsFound = 1;
        return;
    }

    /* handle label declaration (if exists) */
    if (isLabel) {
        /* duplicate check before adding the label to the symbol table */
        if (find_symbol(*symboleTable, label) != NULL) {
            print_first_pass_errors(lineNumber, LABEL_ALREADY_EXISTS);
            *errorsFound = 1;
        } else {
            /* Add label to the symbol table as a code symbol with the current IC */
            add_symbol(symboleTable, label, *IC, SYM_CODE);
        }
    }

    /* extract operands from the line */
    while (isspace(line[*lineIndex])) (*lineIndex)++;

    /* a comma before the first operand is an error. */
    if (line[*lineIndex] == ',') {
        printf("Error in line %d: unexpected comma before the first operand.\n", lineNumber);
        *errorsFound = 1;
        return;
    }

    if (line[*lineIndex] != '\0') {
        /* extract the first operand */
        while (line[*lineIndex] != '\0' && line[*lineIndex] != ',' && !isspace(line[*lineIndex])) {
            if (operandIndex < MAX_LABEL_LENGTH - 1) {
                op1[operandIndex] = line[(*lineIndex)];
                operandIndex++;
                (*lineIndex)++;
            } else {
                (*lineIndex)++;
            }
        }
        op1[operandIndex] = '\0';
        opCount++;

        while (isspace(line[*lineIndex])) (*lineIndex)++;

        /* if a comma is found, extract the second operand */
        if (line[*lineIndex] == ',') {
            (*lineIndex)++;
            while (isspace(line[*lineIndex])) (*lineIndex)++;
            /* a second comma right after the first is an error. */
            if (line[*lineIndex] == ',' || line[*lineIndex] == '\0') {
                printf("Error in line %d: missing operand after comma.\n", lineNumber);
                *errorsFound = 1;
                return;
            }
            operandIndex = 0;
            while (line[*lineIndex] != '\0' && line[*lineIndex] != ',' && !isspace(line[*lineIndex])) {
                if (operandIndex < MAX_LABEL_LENGTH - 1) {
                    op2[operandIndex] = line[(*lineIndex)];
                    operandIndex++;
                    (*lineIndex)++;
                } else {
                    (*lineIndex)++;
                }
            }
            op2[operandIndex] = '\0';
            opCount++;
        }
    }

    /* check the validity number of provided operands against the command requirements */
    if (opCount != cmd->expectedOperands) {
        printf("Error in line %d: Command '%s' expects %d operands, but got %d\n",
               lineNumber, command, cmd->expectedOperands, opCount);
        *errorsFound = 1;
        return;
    }

    /* determine addressing modes for the operands */
    if (opCount == 2) {
        srcMode = determine_addressing_mode(op1);
        destMode = determine_addressing_mode(op2);
    } else if (opCount == 1) {
        srcMode = 0; /* Commands with a single operand treat it as the destination */
        destMode = determine_addressing_mode(op1);
    } else {
        srcMode = 0;
        destMode = 0;
    }

    /* check if addressing modes are valid for the specific command */
    if (cmd->expectedOperands == 2) {
        if (!is_mode_allowed(cmd->allowedSrcModes, srcMode)) {
            printf("Error in line %d: Command '%s' does not allow source addressing mode '%s' (operand: '%s')\n",
                   lineNumber, command, mode_name(srcMode), op1);
            *errorsFound = 1;
            return;
        }
        if (!is_mode_allowed(cmd->allowedDstModes, destMode)) {
            printf("Error in line %d: Command '%s' does not allow destination addressing mode '%s' (operand: '%s')\n",
                   lineNumber, command, mode_name(destMode), op2);
            *errorsFound = 1;
            return;
        }
    } else if (cmd->expectedOperands == 1) {
        if (!is_mode_allowed(cmd->allowedDstModes, destMode)) {
            printf("Error in line %d: Command '%s' does not allow addressing mode '%s' for its operand '%s'\n",
                   lineNumber, command, mode_name(destMode), op1);
            *errorsFound = 1;
            return;
        }
    }

    /* encode the first instruction word using bitwise shifts */
    /* Layout: Opcode (bits 8-11), Funct (bits 4-7), Source Mode (bits 2-3), Dest Mode (bits 0-1) */
    firstWord = (cmd->opcode << 8) | (cmd->funct << 4) | (srcMode << 2) | (destMode);
    codeImage[*IC].value = firstWord;   /* put in the code image array */
    codeImage[*IC].are   = 'A';         /* first word is always absolute */
    (*IC)++;

    /* encode subsequent words for operands if present */
    if (opCount >= 1) {
        for (opIndex = 0; opIndex < opCount; opIndex++) {
            /* logic for selecting the correct operand */
            if (opCount == 2) {
                if (opIndex == 0) {
                    currentOp = op1;
                    currentMode = srcMode;
                } else {
                    currentOp = op2;
                    currentMode = destMode;
                }
            } else {
                /* opCount == 1 */
                currentOp = op1;
                currentMode = destMode;
            }

            if (currentMode == 0) {
                /* immediate addressing: convert string to integer, skipping the '#' */
                codeImage[*IC].value = atoi(currentOp + 1);
                codeImage[*IC].are   = 'A';
                (*IC)++;
            }
            else if (currentMode == 3) {
                /* register addressing: set the bit corresponding to the register number */
                regNum = currentOp[1] - '0';
                codeImage[*IC].value = (1 << regNum);
                codeImage[*IC].are   = 'A';
                (*IC)++;
            }
            else {
                /* direct or relative addressing: address will be resolved in second pass */
                codeImage[*IC].value = 0;
                codeImage[*IC].are   = 'A';   /* second pass will set the real value and ARE */
                (*IC)++;
            }
        }
    }
}

/*
 * Main loop of the first pass.
 * Reads the .am file, builds symbol table, and encodes the first instruction words.
 */
int run_first_pass(const char *filename, SymbolNode **symboleTable, int *IC, int *DC, CodeWord codeImage[], int dataImage[] ) {
    FILE *file;                              /* input .am file handle. */
    char line[MAX_LINE_LENGTH];              /* fgets buffer for one line. */
    int lineNumber = 0;                      /* line counter for error messages, 1-based. */
    int errorsFound = 0;                     /* set to 1 if any error was found in this pass. */
    int tempUtilResult = 0;                  /* return value from is_legal_macro_or_label_name. */
    int commaExpected = 0;                   /* in .data parsing - 1 means we expect a comma next, 0 a number. */
    int emptyData = 1;                       /* in .data parsing - 1 if no values found yet, 0 if at least one. */
    char word[MAX_LINE_LENGTH];              /* first token of the line - either a label or a command. */
    int lineIndex = 0;                       /* cursor position in the line buffer. */
    int bufferIndex = 0;                     /* cursor position in the output buffer (word/label/command). */
    int isLabel = 0;                         /* flag: 1 if the first token was a label declaration. */
    char label[MAX_LABEL_LENGTH] = {0};      /* label name extracted from the line if isLabel is 1. */
    char command[MAX_LINE_LENGTH] = {0};     /* command or directive name (after the label if any). */
    int actualLabelLength = 0;               /* true length of the label in source, even past the buffer. */
    int extraChar;                           /* char from fgetc when we throw away the rest of a too-long line. */
    int numCharIdx;                          /* index into tempNum buffer while reading a .data value. */
    char tempNum[30];                        /* buffer that holds a .data value as a string before atoi. */
    int numValue;                            /* the int value of a .data entry after atoi, before range check. */

    /* initialyze counters */
    *IC = INITIAL_IC;
    *DC = 0;

    file = fopen(filename, "r");
    if (file == NULL) {
        return COUlD_NOT_OPEN_PROJECT_FILES;
    }

    /* loop through file line by line */
    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        lineIndex = 0;
        bufferIndex = 0;
        isLabel = 0;
        memset(label, 0, MAX_LABEL_LENGTH);
        memset(command, 0, MAX_LINE_LENGTH);
        actualLabelLength = 0;


        lineNumber++;

        /* check if the line was too long for our buffer */
        if (strchr(line, '\n') == NULL && strlen(line) == MAX_LINE_LENGTH - 1) {
            printf("Error in line %d: line is too long (max 80 characters).\n", lineNumber);
            errorsFound = 1;
            /* consume the rest of the line until newline or EOF */
            while ((extraChar = fgetc(file)) != EOF && extraChar != '\n') {
                /* throw away the extra chars */
            }
            continue;
        }

        /* skip empty lines */
        while (isspace(line[lineIndex])) lineIndex++;

        /* skip comment lines or fully empty lines */
        if ( line[lineIndex] == '\0' || line[lineIndex] == ';') continue;

        /* extraction of the words in the line (stop if it's a label, end of line or space char) */

        while (!isspace(line[lineIndex]) && line[lineIndex] != '\0' && line[lineIndex] != ':') {
            if (bufferIndex < MAX_LABEL_LENGTH - 1) {
                word[bufferIndex] = line[lineIndex];
                bufferIndex++;
            }
            actualLabelLength++;
            lineIndex++;
        }

        word[bufferIndex] = '\0';

        /* check if it is a  declaration of a label */
        if (line[lineIndex] == ':') {
            isLabel = 1;
            strcpy(label,word);
            lineIndex++;

            /* check actual length first */
            if (actualLabelLength >= MAX_LABEL_LENGTH) {
                print_first_pass_errors(lineNumber, LABEL_TOO_LONG);
                errorsFound = 1;
                continue;
            }
            tempUtilResult = is_legal_macro_or_label_name(label, 0);
            if (tempUtilResult != VALID_NAME) {
                print_first_pass_errors(lineNumber, tempUtilResult);
                errorsFound = 1;
                continue;
            }
        }

        /* return the cursor back if the break didn't happen because of the ":" char so we will be able to read the line again */
        if (!isLabel) lineIndex -= bufferIndex;

        /* skip the space chars */
        while (isspace(line[lineIndex])) lineIndex++;

        /* extract the command or directive */
        bufferIndex = 0;
        while (!isspace(line[lineIndex]) && line[lineIndex] != '\0') {
            if ( bufferIndex < MAX_LINE_LENGTH - 1) {
                command[bufferIndex] = line[lineIndex];
                bufferIndex++;
                lineIndex++;

            }
            else lineIndex++;

        }
        command[bufferIndex] = '\0';

        /* handle data directives (.data or .string) */
        if (strcmp(command, ".data") == 0 || strcmp(command, ".string") == 0) {
            if (isLabel) {
                /* duplicate check before adding */
                if (find_symbol(*symboleTable, label) != NULL) {
                    print_first_pass_errors(lineNumber, LABEL_ALREADY_EXISTS);
                    errorsFound = 1;
                } else {
                    add_symbol(symboleTable, label, *DC, SYM_DATA);
                }
            }

            if (strcmp(command, ".string") == 0) {

                /*check if the string start with (") char */
                while (isspace(line[lineIndex])) lineIndex++;
                if (line[lineIndex] != '\"') {
                    print_first_pass_errors(lineNumber, INVALID_DATA_PARAMETERS);
                    errorsFound = 1;
                }
                else {

                    /* skip the opening quote and copy every char of the string into dataImage until the closing quote. */
                    lineIndex++;
                    while (line[lineIndex] != '\"' && line[lineIndex] != '\0') {
                        dataImage[*DC] = line[lineIndex];
                        (*DC)++;
                        lineIndex++;
                    }

                    /* checking if we reach the end of the line without a closing quote */
                    if (line[lineIndex] == '\0') {
                        print_first_pass_errors(lineNumber, INVALID_DATA_PARAMETERS);
                        errorsFound = 1;

                    }
                    else {
                        dataImage[*DC] = '\0';
                        (*DC)++; /* considering the '/0 ' char */
                        lineIndex++;

                        /* nothing should be after the closing quote except whitespace. */
                        while (isspace(line[lineIndex])) lineIndex++;
                        if (line[lineIndex] != '\0') {
                            print_first_pass_errors(lineNumber, INVALID_DATA_PARAMETERS);
                            errorsFound = 1;
                        }

                    }
                }
            }

            else if (strcmp(command, ".data") == 0) {

                commaExpected = 0;
                emptyData = 1;

                /* loop over the .data values, alternating between numbers and commas. */
                /* commaExpected tracks if the next non-space char should be a comma or a number. */
                while (line[lineIndex] != '\0') {
                    if (isspace(line[lineIndex])) {
                        lineIndex++;
                        continue;
                    }
                    if (line[lineIndex] == ',') {
                        if (!commaExpected) {
                            print_first_pass_errors(lineNumber, INVALID_DATA_PARAMETERS);
                            errorsFound = 1;
                            break;
                        }
                        commaExpected = 0;
                        lineIndex++;
                    }
                    /* situation cases that check the corectness of the signed number we wish to add to the data image */
                    else if (isdigit(line[lineIndex]) || line[lineIndex] == '+' || line[lineIndex] == '-') {

                        numCharIdx = 0;

                        if (line[lineIndex] == '+' || line[lineIndex] == '-') {
                            tempNum[numCharIdx] = line[lineIndex];
                            numCharIdx++;
                            lineIndex++;
                        }


                        if (!isdigit(line[lineIndex])) {
                            print_first_pass_errors(lineNumber, INVALID_DATA_PARAMETERS);
                            errorsFound = 1;
                            break;
                        }

                        while (isdigit(line[lineIndex])) {
                            tempNum[numCharIdx] = line[lineIndex];
                            numCharIdx++;
                            lineIndex++;
                        }

                        /* adding the number the data image array with stop sign */
                        tempNum[numCharIdx] = '\0';

                        /* check the value fits in 12 bit two's complement range. assumption: the machine is 12 bit and has 4096 cells. */
                        numValue = atoi(tempNum);
                        if (numValue < -2048 || numValue > 2047) {
                            printf("Error in line %d: data value %d is out of range (-2048 to 2047).\n",
                                   lineNumber, numValue);
                            errorsFound = 1;
                            break;
                        }
                        dataImage[*DC] = numValue;
                        (*DC) ++;
                        commaExpected = 1;
                        emptyData = 0;
                    }
                    /* not a valid data value */
                    else {
                        print_first_pass_errors(lineNumber, INVALID_DATA_PARAMETERS);
                        errorsFound = 1;
                        break;
                    }
                }

                if (emptyData || (!commaExpected && line[lineIndex] == '\0')) {
                    print_first_pass_errors(lineNumber, INVALID_DATA_PARAMETERS);
                    errorsFound = 1;
                }
            }
        }
        /* handle .entry and .extern directives */
        else if (strcmp(command, ".entry") == 0 || strcmp(command, ".extern") == 0) {
            char operandLabel[MAX_LABEL_LENGTH];
            int validationResult;
            if (isLabel) {
                printf("Warning in line %d: Label '%s' before %s directive is ignored.\n", lineNumber, label, command);
            }

            while (isspace(line[lineIndex])) lineIndex++;

            bufferIndex=0;
            while (!isspace(line[lineIndex]) && line[lineIndex]!='\0') {
                if (bufferIndex < MAX_LABEL_LENGTH - 1) {
                    operandLabel[bufferIndex] = line[lineIndex];
                    bufferIndex++;
                    lineIndex++;
                }
                else lineIndex++;
            }
            operandLabel[bufferIndex] = '\0';

            validationResult = is_legal_macro_or_label_name(operandLabel, 0);
            if (validationResult != VALID_NAME) {
                print_first_pass_errors(lineNumber, validationResult);
                errorsFound = 1;
            }
            else {
                while (isspace(line[lineIndex])!=0) lineIndex++;



                if (line[lineIndex]!='\0'){
                    print_first_pass_errors(lineNumber, INVALID_DATA_PARAMETERS);
                    errorsFound = 1;
                }

                else {
                    if (strcmp(command, ".extern") == 0)
                        add_symbol(symboleTable, operandLabel, 0, SYM_EXTERNAL);
                }
            }
        }

        /* if the command is not a directive, it must be an instruction */
        else {
            parse_instruction(line, &lineIndex, command, isLabel, label, IC, codeImage, symboleTable, lineNumber, &errorsFound);
        }


    }
    fclose(file);

    /* update data symbols addresses after first pass ends */
    if (!errorsFound) {
        update_data_symbols(*symboleTable, *IC);
    }

    if (errorsFound) {
        return 0; /* return failure code */
    } else {
        return 1; /* return success code */
    }

}
