#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "first_pass.h"
#include "errors_messages.h"
#include "symbol_table.h"

/* function that print all the errors of the first pass */
void print_first_pass_errors(int line_number, int error_code) {
	printf("Error in line: %d", line_number);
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

	int run_first_pass(const char *filename, SymbolNode **symbole_table, int *IC, int *DC ) {
		FILE *file;
		char line[MAX_LINE_LENGTH];
		int line_number = 0;
		int errors_found = 0;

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

			if (line[i] == ':') {
				is_label = 1;
				strncpy(label,word);
			}

			/* return the cursor back if the break didn't happen because of the ":" char so we will be able to read the line again */
			if (!is_label) i -= j;

			/* skip the space chars */
			while (isspace) i++;

			j = 0;
			while (!isspace(line[i]) && line[i] != '\0') {
				if ( j < MAX_LINE_LENGTH - 1) {
					command[j] = line[i];
					j++;
					i++;

				}
				command[j] = '\0';



			}


		}

	}
}

