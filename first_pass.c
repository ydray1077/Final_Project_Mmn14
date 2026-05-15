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
void parse_instruction(char *line, int *i, char *command, int isLabel, char *label,
					   int *IC, CodeWord codeImage[], SymbolNode **symboleTable,
					   int lineNumber, int *errorsFound) {

	const commandDef *cmd;
	char op1[MAX_LABEL_LENGTH] = {0};
	char op2[MAX_LABEL_LENGTH] = {0};
	int opCount = 0;
	int j = 0;
	int srcMode = 0, destMode = 0;
	int firstWord = 0;
	char *currentOp;
	int currentMode;
	int k;
	int regNum;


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
    while (isspace(line[*i])) (*i)++;

    if (line[*i] != '\0') {
        while (line[*i] != '\0' && line[*i] != ',' && !isspace(line[*i])) {
            if (j < MAX_LABEL_LENGTH - 1) {
	            op1[j] = line[(*i)];
            	j++;
            	(*i)++;
            }

            else (*i)++;
        }
        op1[j] = '\0';
        opCount++;

        while (isspace(line[*i])) (*i)++;

        /* if a comma is found, extract the second operand */
        if (line[*i] == ',') {
            (*i)++;
            while (isspace(line[*i])) (*i)++;
            j = 0;
            while (line[*i] != '\0' && !isspace(line[*i])) {
                if (j < MAX_LABEL_LENGTH - 1) {
	                op2[j] = line[(*i)];
                	j++;
                	(*i)++;
                }
                else (*i)++;
            }
            op2[j] = '\0';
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

	if (opCount >= 1) {
		for (k = 0; k < opCount; k++) {
			/* logic for selecting the correct operand */
			if (opCount == 2) {
				if (k == 0) {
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
				codeImage[*IC].value = 0;
				codeImage[*IC].are   = 'A';   /* second pass will set the real value and ARE */
				(*IC)++;
			}
        }
    }
}

	int run_first_pass(const char *filename, SymbolNode **symboleTable, int *IC, int *DC, CodeWord codeImage[], int dataImage[] ) {
		FILE *file;
		char line[MAX_LINE_LENGTH];
		int lineNumber = 0;
		int errorsFound = 0;
		int tempUtilResult = 0;
		int commaExpected = 0;
		int emptyData = 1;

		/*initialyze counters*/
		*IC = INITIAL_IC;
		*DC = 0;

		file = fopen(filename, "r");
		if (file == NULL) {
			return COUlD_NOT_OPEN_PROJECT_FILES;
		}

		while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
			char word[MAX_LINE_LENGTH];
			int i = 0;
			int j = 0;
			int isLabel = 0;
			char label[MAX_LABEL_LENGTH] = {0};
			char command[MAX_LINE_LENGTH] = {0};
			int actualLabelLength = 0;

			lineNumber++;

			while (isspace(line[i])) i++;


			if ( line[i] == '\0' || line[i] == ';') continue;

			/* extraction of the words in the line (stop if it's a label, end of line or space char) */

			while (!isspace(line[i]) && line[i] != '\0' && line[i] != ':') {
				if (j < MAX_LABEL_LENGTH - 1) {
					word[j] = line[i];
					j++;
				}
				actualLabelLength++;
				i++;
			}
			word[j] = '\0';

			/* check if it is a  declaration of a label */
			if (line[i] == ':') {
				isLabel = 1;
				strcpy(label,word);
				i++;

				/* check actual length first - the buffer can truncate long labels,
				 * so we use actualLabelLength to catch labels that don't fit.
				 */
				if (actualLabelLength >= MAX_LABEL_LENGTH) {
					print_first_pass_errors(lineNumber, LABEL_TOO_LONG);
					errorsFound = 1;
					isLabel = 0;
				}
				else {
					/* check the correctness of the label name */
					tempUtilResult = is_legal_macro_or_label_name(label, 0);
					if (tempUtilResult != VALID_NAME) {
						print_first_pass_errors(lineNumber, tempUtilResult);
						errorsFound = 1;
						isLabel = 0;
					}
				}
			}

			/* return the cursor back if the break didn't happen because of the ":" char so we will be able to read the line again */
			if (!isLabel) i -= j;

			/* skip the space chars */
			while (isspace(line[i])) i++;

			j = 0;
			while (!isspace(line[i]) && line[i] != '\0') {
				if ( j < MAX_LINE_LENGTH - 1) {
					command[j] = line[i];
					j++;
					i++;

				}
				else i++;

			}
			command[j] = '\0';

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
					while (isspace(line[i])) i++;
					if (line[i] != '\"') {
						print_first_pass_errors(lineNumber, INVALID_DATA_PARAMETERS);
						errorsFound = 1;
					}
					else {

						/* adding to the sum of the data counter and saving the char into the array */
						i++;
						while (line[i] != '\"' && line[i] != '\0') {
							dataImage[*DC] = line[i];
							(*DC)++;
							i++;
						}

						/* checking if we reach the end of the line without a closing quote */
						if (line[i] == '\0') {
							print_first_pass_errors(lineNumber, INVALID_DATA_PARAMETERS);
							errorsFound = 1;

						}
						else {
							dataImage[*DC] = '\0';
							(*DC)++; /* considering the '/0 ' char */
							i++;

						}
					}
				}

				else if (strcmp(command, ".data") == 0) {

					commaExpected = 0;
					emptyData = 1;


					while (line[i] != '\0') {
						if (isspace(line[i])) {
							i++;
							continue;
						}
						if (line[i] == ',') {
							if (!commaExpected) {
								print_first_pass_errors(lineNumber, INVALID_DATA_PARAMETERS);
								errorsFound = 1;
								break;
							}
							commaExpected = 0;
							i++;
						}
						/* situation cases that check the corectness of the signed number we wish to add to the data image */
						else if (isdigit(line[i]) || line[i] == '+' || line[i] == '-') {

							char tempNum[30];
							int t = 0;

							if (line[i] == '+' || line[i] == '-') {
								tempNum[t] = line[i];
								t++;
								i++;
							}


							if (!isdigit(line[i])) {
								print_first_pass_errors(lineNumber, INVALID_DATA_PARAMETERS);
								errorsFound = 1;
								break;
							}

							while (isdigit(line[i])) {
								tempNum[t] = line[i];
								t++;
								i++;
							}

							/*adding the number the data image array with stop sign */
							tempNum[t] = '\0';
							dataImage[*DC] = atoi(tempNum);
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

					if (emptyData || (!commaExpected && line[i] == '\0')) {
						print_first_pass_errors(lineNumber, INVALID_DATA_PARAMETERS);
						errorsFound = 1;
					}
				}
			}
			else if (strcmp(command, ".entry") == 0 || strcmp(command, ".extern") == 0) {
				char operandLabel[MAX_LABEL_LENGTH];
				int validationResult;
				if (isLabel) {
					printf("Warning in line %d: Label '%s' before %s directive is ignored.\n", lineNumber, label, command);
				}

				while (isspace(line[i])) i++;

				j=0;
				while (!isspace(line[i]) && line[i]!='\0') {
					if (j < MAX_LABEL_LENGTH - 1) {
						operandLabel[j] = line[i];
						j++;
						i++;
					}
					else i++;
				}
				operandLabel[j] = '\0';

				validationResult = is_legal_macro_or_label_name(operandLabel, 0);
				if (validationResult != VALID_NAME) {
					print_first_pass_errors(lineNumber, validationResult);
					errorsFound = 1;
				}
				else {
					while (isspace(line[i])!=0) i++;



					if (line[i]!='\0'){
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
				parse_instruction(line, &i, command, isLabel, label, IC, codeImage, symboleTable, lineNumber, &errorsFound);
			}


		}
		fclose(file);

		if (!errorsFound) {
			update_data_symbols(*symboleTable, *IC);
		}

	if (errorsFound) {
		return 0;
	} else {
		return 1;
	}



	}