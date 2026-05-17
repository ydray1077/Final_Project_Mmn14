#include <stdio.h>
#include "utils.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "errors_messages.h"
#include "first_pass.h"
#define MAX_LINE_LEN 82


int is_empty_or_comment(char *line) {
    /* TODO   להתמודד עם שורת הערה שארוכה יותר מ80 תווים   */
    char *pointer = line;


    while (*pointer && isspace(*pointer)) pointer++;

    if (*pointer == '\0' || *pointer == ';') return (1);

    return (0);
}


int open_files(const char *fileName, FILE **asFile, FILE **amFile) {
    char *asName, *amName;

    *asFile = NULL;
    *amFile = NULL;
    /* prepare the name of the files from main*/

    asName = (char *)malloc(strlen(fileName) + 4);
    amName = (char *)malloc(strlen(fileName) + 4);

    if (asName == NULL || amName == NULL) {
        printf("Error allocating memory for asName/amName\n");
        free(asName); free(amName);
        return COUlD_NOT_OPEN_PROJECT_FILES;
    }

    strcpy(asName, fileName);
    strcat(asName, ".as");

    strcpy(amName, fileName);
    strcat(amName, ".am");

    /* open the source file for reading */
    *asFile = fopen(asName, "r");
    if (*asFile == NULL) {
        printf("Error opening file %s.\n",amName);
        free(asName); free(amName);
        return(0);
    }

    /* create the output (.am) file for writing. */
    *amFile = fopen(amName, "w");
    if (*amFile == NULL) {
        printf("Error creating file %s.\n",amName);
        fclose(*asFile);
        free(asName); free(amName);
        return(0);
    }
    free(asName); free(amName);
    return(1);
}

int is_legal_macro_or_label_name(const char *name, const int allowUnderscore) {
    int loopIndex;          /* generic loop index, reused across the three checks below. */
    int numOfCmds;          /* size of the reserved commands array. */
    int numOfDirevs;        /* size of the reserved directives array. */


    /* reserved commands and directives */

    const char *cmds[] = {"mov", "cmp", "add", "sub", "not", "clr", "lea", "inc", "dec", "jmp", "bne", "red", "prn", "jsr", "rts", "stop"};
    const char *direvs[] = {"data", "string", "entry", "extern"};

    numOfCmds = sizeof(cmds) / sizeof(cmds[0]);
    numOfDirevs = sizeof(direvs) / sizeof(direvs[0]);


    /*checking the name isn't empty and start with letter*/
    if (name == NULL || *name == '\0') return NAME_IS_EMPTY;

    /* checking if the name start with a letter */
    if (!isalpha(name[0])) return NAME_NOT_START_WITH_LETTER;

    /* length check for label */
    if (strlen(name) > MAX_LABEL_LENGTH) return LABEL_TOO_LONG;

    /* checking its include numbers and letters only (and underscores if we are in a macro) */
    for (loopIndex = 0; name[loopIndex] != '\0'; loopIndex++) {
        if (!isalnum(name[loopIndex])) {
            /* checking if we are in a macro before decide rejecting the name */
            if (allowUnderscore == 1 && name[loopIndex] == '_') {
                continue; /* underscore is allowed, move to next char */
            }
            return NAME_CONTAINS_INVALID_CHARS;
        }
    }

    /* checking if it is a name of a register */
    if (strlen(name) == 2 && name[0] == 'r' && name[1]>= '0' && name[1] <= '7') {return NAME_IS_REGISTER;}

    /*check if it is an existing command */
    for (loopIndex = 0; loopIndex < numOfCmds; loopIndex++) if (strcmp(name, cmds[loopIndex]) == 0) return NAME_IS_COMMAND;

    /*check if it is an existing directive */
    for (loopIndex = 0; loopIndex < numOfDirevs; loopIndex++) if (strcmp(name, direvs[loopIndex]) == 0) return NAME_IS_DIRECTIVE;

    /* check if it is a reserved word for declaring macros */
    if (strcmp(name, "mcro") == 0 || strcmp(name, "mcroend") == 0) {
        return NAME_IS_MACRO_KEYWORD;
    }

    /* name is legal!*/
    return VALID_NAME;
}

/* determines the addressing mode of an operand. */
int determine_addressing_mode(char *operand) {
    /* Immediate addressing mode */
    if (operand[0] == '#') return 0;

    /* relative addressing mode */
    if (operand[0] == '%') return 2;

    /* direct register addressing mode (check also if it writen correctly)*/
    if (operand[0] == 'r' && isdigit(operand[1]) && operand[2] == '\0') {
        int regNum = operand[1] - '0';
        if (regNum >= 0 && regNum <= 7) return 3;
    }

    /* if none of the above match, it's a label */
    return 1;
}
