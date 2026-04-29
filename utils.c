#include <stdio.h>
#include "utils.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "errors_messages.h"
#define MAX_LINE_LEN 82


int IsEmptyOrComment(char *line) {
    /* TODO   להתמודד עם שורת הערה שארוכה יותר מ80 תווים   */
    char *pointer = line;


    while (*pointer && isspace(*pointer)) pointer++;

    if (*pointer == '\0' || *pointer == ';') return (1);

    return (0);
}


int OpenFiles(const char *file_name, FILE **as_file, FILE **am_file) {
    char *asName, *amName;

    *as_file = NULL;
    *am_file = NULL;
    /* prepare the name of the files from main*/

    asName = (char *)malloc(strlen(file_name) + 4);
    amName = (char *)malloc(strlen(file_name) + 4);

    if (asName == NULL || amName == NULL) {
        printf("Error allocating memory for asName/amName\n");
        free(asName); free(amName);
        return COUlD_NOT_OPEN_PROJECT_FILES;
    }

    strcpy(asName, file_name);
    strcat(asName, ".as");

    strcpy(amName, file_name);
    strcat(amName, ".am");

    /* open the source file for reading */
    *as_file = fopen(asName, "r");
    if (*as_file == NULL) {
        printf("Error opening file %s.\n",amName);
        free(asName); free(amName);
        return(0);
    }

    /* create the output (.am) file for writing. */
    *am_file = fopen(amName, "w");
    if (*am_file == NULL) {
        printf("Error creating file %s.\n",amName);
        fclose(*as_file);
        free(asName); free(amName);
        return(0);
    }
    free(asName); free(amName);
    return(1);
}

int IsLegalMacroOrLabelName(const char *name) {
    int i;
    int num_of_cmds;
    int num_of_direvs;


    /* reserved commands and directives */

    const char *cmds[] = {"mov", "cmp", "add", "sub", "not", "clr", "lea", "inc", "dec", "jmp", "bne", "red", "prn", "jsr", "rts", "stop"};
    const char *direvs[] = {"data", "string", "entry", "extern"};

    num_of_cmds = sizeof(cmds) / sizeof(cmds[0]);
    num_of_direvs = sizeof(direvs) / sizeof(direvs[0]);


    /*checking the name isn't empty and start with letter*/
    if (name == NULL || *name == '\0') return NAME_IS_EMPTY;

    /* checking if the name start with a letter */
    if (!isalpha(name[0])) return NAME_NOT_START_WITH_LETTER;

    /*checking its include numbers and letters only */
    for ( i=0; name[i] != '\0'; i++) if (!isalnum(name[i])) return NAME_CONTAINS_INVALID_CHARS;

    /* checking if it is a name of a register */
    if (strlen(name) == 2 && name[0] == 'r' && name[1]>= '0' && name[1] <= '7') {return NAME_IS_REGISTER;}

    /*check if it is an existing command */
    for ( i=0; i < num_of_cmds; i++) if (strcmp(name,cmds[i]) == 0) return NAME_IS_COMMAND;

    /*check if it is an existing directive */
    for ( i=0; i < num_of_direvs; i++) if (strcmp(name,direvs[i]) == 0) return NAME_IS_DIRECTIVE;

    /* check if it is a reserved word for declaring macros */
    if (strcmp(name, "mcro") == 0 || strcmp(name, "mcroend") == 0) {
        return NAME_IS_MACRO_KEYWORD;
    }

    /* name is legal!*/
    return VALID_NAME;
}

/* determines the addressing mode of an operand. */
int determineAddressingMode(char *operand) {
    /* Immediate addressing mode */
    if (operand[0] == '#') return 0;

    /* relative addressing mode */
    if (operand[0] == '%') return 2;

    /* direct register addressing mode (check also if it writen correctly)*/
    if (operand[0] == 'r' && isdigit(operand[1]) && operand[2] == '\0') {
        int reg_num = operand[1] - '0';
        if (reg_num >= 0 && reg_num <= 7) return 3;
    }

    /* if none of the above match, it's a label */
    return 1;
}