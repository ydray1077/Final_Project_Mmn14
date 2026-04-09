#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "first_pass.h"
#include "errors_messages.h"
#include "symbol_table.h"
#include "utils.h"
#include "instructions.h"
/* function that print all the errors of the first pass */
void printFirstPassErrors(int line_number, int error_code) {
	printf("Error in line %d: ", line_number);
	switch (error_code) {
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
void parseInstruction(char *line, int *i, char *command, int is_label, char *label,
                       int *IC, int codeImage[], SymbolNode **symbole_table,
                       int line_number, int *errors_found) {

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
        printf("Error in line %d: Unknown command '%s'\n", line_number, command);
        *errors_found = 1;
        return;
    }

    /* handle label declaration (if exists) */
    if (is_label) {
        /* Add label to the symbol table as a code symbol with the current IC */
        addSymbol(symbole_table, label, *IC, SYM_CODE);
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
    if (opCount != cmd->expected_operands) {
        printf("Error in line %d: Command '%s' expects %d operands, but got %d\n",
               line_number, command, cmd->expected_operands, opCount);
        *errors_found = 1;
        return;
    }

    /* determine addressing modes for the operands */
    if (opCount == 2) {
        srcMode = determineAddressingMode(op1);
        destMode = determineAddressingMode(op2);
    } else if (opCount == 1) {
        srcMode = 0; /* Commands with a single operand treat it as the destination */
        destMode = determineAddressingMode(op1);
    } else {
        srcMode = 0;
        destMode = 0;
    }

    /* encode the first instruction word using bitwise shifts */
    /* Layout: Opcode (bits 8-11), Funct (bits 4-7), Source Mode (bits 2-3), Dest Mode (bits 0-1) */
    firstWord = (cmd->opcode << 8) | (cmd->funct << 4) | (srcMode << 2) | (destMode);
    codeImage[*IC] = firstWord; /* put in the code image array */
    (*IC)++;

	if (opCount >= 1) {
		for (k = 0; k < opCount; k++) {
			/* logic for selecting the correct operand */
			if (opCount == 2) {
				currentOp = (k == 0) ? op1 : op2;
				currentMode = (k == 0) ? srcMode : destMode;
			} else {
				/* opCount == 1 */
				currentOp = op1;
				currentMode = destMode;
			}

			if (currentMode == 0) {
				/* immediate addressing: convert string to integer, skipping the '#' */
				codeImage[*IC] = atoi(currentOp + 1);
				(*IC)++;
			}
			else if (currentMode == 3) {
				/* register addressing: set the bit corresponding to the register number */
				regNum = currentOp[1] - '0';
				codeImage[*IC] = (1 << regNum);
				(*IC)++;
			}
			else {
				codeImage[*IC] = 0;
				(*IC)++;
			}
        }
    }
}

	int run_first_pass(const char *filename, SymbolNode **symbole_table, int *IC, int *DC, int codeImage[], int data_image[] ) {
		FILE *file;
		char line[MAX_LINE_LENGTH];
		int line_number = 0;
		int errors_found = 0;
		int temp_util_result = 0;
		int comma_expected = 0;
		int empty_data = 1;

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
			int is_label = 0;
			char label[MAX_LABEL_LENGTH] = {0};
			char command[MAX_LINE_LENGTH] = {0};

			line_number++;

			while (isspace(line[i])) i++;


			if ( line[i] == '\0' || line[i] == ';') continue;

			/* extraction of the words in the line (stop if it's a label, end of line or space char) */

			while (!isspace(line[i]) && line[i] != '\0' && line[i] != ':') {
				if ( j < MAX_LABEL_LENGTH - 1) {
					word[j] = line[i];
					j++;
					i++;

				}
				else i++;

			}
			word[j] = '\0';

			/* check if it is a  declaration of a label */
			if (line[i] == ':') {
				is_label = 1;
				strcpy(label,word);
				i++;

				/* check the correctness of the label name */
				temp_util_result = IsLegalMacroOrLabelName(label);
				if (temp_util_result != VALID_NAME) {
					printFirstPassErrors(line_number, temp_util_result);
					errors_found = 1;
					is_label =0;
				}
			}

			/* return the cursor back if the break didn't happen because of the ":" char so we will be able to read the line again */
			if (!is_label) i -= j;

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
				if (is_label) {
					addSymbol(symbole_table, label, *DC, SYM_DATA);
				}

				if (strcmp(command, ".string") == 0) {

					/*check if the string start with (") char */
					while (isspace(line[i])) i++;
					if (line[i] != '\"') {
						printFirstPassErrors(line_number, INVALID_DATA_PARAMETERS);
						errors_found = 1;
					}
					else {

						/* adding to the sum of the data counter and saving the char into the array */
						i++;
						while (line[i] != '\"' && line[i] != '\0') {
							data_image[*DC] = line[i];
							(*DC)++;
							i++;
						}

						/* checking if we reach the end of the line without a closing quote */
						if (line[i] == '\0') {
							printFirstPassErrors(line_number, INVALID_DATA_PARAMETERS);
							errors_found = 1;

						}
						else {
							data_image[*DC] = '\0';
							(*DC)++; /* considering the '/0 ' char */
							i++;

						}
					}
				}

				else if (strcmp(command, ".data") == 0) {

					comma_expected = 0;
					empty_data = 1;


					while (line[i] != '\0') {
						if (isspace(line[i])) {
							i++;
							continue;
						}
						if (line[i] == ',') {
							if (!comma_expected) {
								printFirstPassErrors(line_number, INVALID_DATA_PARAMETERS);
								errors_found = 1;
								break;
							}
							comma_expected = 0;
							i++;
						}
						/* situation cases that check the corectness of the signed number we wish to add to the data image */
						else if (isdigit(line[i]) || line[i] == '+' || line[i] == '-') {

							char temp_num[30];
							int t = 0;

							if (line[i] == '+' || line[i] == '-') {
								temp_num[t] = line[i];
								t++;
								i++;
							}


							if (!isdigit(line[i])) {
								printFirstPassErrors(line_number, INVALID_DATA_PARAMETERS);
								errors_found = 1;
								break;
							}

							while (isdigit(line[i])) {
								temp_num[t] = line[i];
								t++;
								i++;
							}

							/*adding the number the data image array with stop sign */
							temp_num[t] = '\0';
							data_image[*DC] = atoi(temp_num);
							(*DC) ++;
							comma_expected = 1;
							empty_data = 0;
						}
						/* not a valid data value */
						else {
							printFirstPassErrors(line_number, INVALID_DATA_PARAMETERS);
							errors_found = 1;
							break;
						}
					}

					if (empty_data || (!comma_expected && line[i] == '\0')) {
						printFirstPassErrors(line_number, INVALID_DATA_PARAMETERS);
						errors_found = 1;
					}
				}
			}
			else if (strcmp(command, ".entry") == 0 || strcmp(command, ".extern") == 0) {
				char operand_label[MAX_LABEL_LENGTH];
				int validation_result;
				if (is_label) {
					printf("Warning in line %d: Label '%s' before %s directive is ignored.\n", line_number, label, command);
				}

				while (isspace(line[i])) i++;

				j=0;
				while (!isspace(line[i]) && line[i]!='\0') {
					if (j < MAX_LABEL_LENGTH - 1) {
						operand_label[j] = line[i];
						j++;
						i++;
					}
					else i++;
				}
				operand_label[j] = '\0';

				validation_result = IsLegalMacroOrLabelName(operand_label);
				if (validation_result != VALID_NAME) {
					printFirstPassErrors(line_number, validation_result);
					errors_found = 1;
				}
				else {
					while (isspace(line[i])!=0) i++;



					if (line[i]!='\0'){
						printFirstPassErrors(line_number, INVALID_DATA_PARAMETERS);
						errors_found = 1;
					}

					else {
						if (strcmp(command, ".extern") == 0)
							addSymbol(symbole_table, operand_label, 0, SYM_EXTERNAL);
					}
				}
			}


		}
		fclose(file);

		if (!errors_found) {
			updateDataSymbols(*symbole_table, *IC);
		}

		return errors_found;

	}
