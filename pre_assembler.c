#include <stdio.h>
#include "pre_assembler.h"
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include "macro_queues.h"
#include "utils.h"

#define MAX_LINE_LEN 82

int IsEmptyOrComment(char *line) {
    char *p = line;

    while (*p && isspace(*p)) p++;

    if (*p == '\0' || *p == ';') return (1);

    return (0);
}

int pre_assembler(const char *filename) {

    FILE *fileAs = NULL, *fileAm = NULL;
    char line[MAX_LINE_LEN];
    char tempLine[MAX_LINE_LEN];
    char *currMacroName;
    char *word;
    int isMacro = 0;

    MacroNode *macroHeadList = NULL;
    MacroNode *currentMacro = NULL;
    MacroNode *foundMacro = NULL;
    MacroLine *lineAssistant = NULL;


    /* return an error message if file doesn't open correctly */
    if (!OpenFiles(filename,&fileAs,&fileAm)) return 0;

    /*scanning file loop - read file line by line and parse macros and expand them*/

    while (fgets(line, MAX_LINE_LEN, fileAs) != NULL) {


        /*cutting words from the whole line by "white" chars*/
        strcpy(tempLine, line);
        word = strtok(tempLine, " \t\n");

        /*check if the word is a macro*/
        if (word != NULL && strcmp(word, "mcro") == 0) {
            isMacro = 1;
             currMacroName = strtok(NULL, " \t\n");
            if (currMacroName != NULL) {
                printf("Macro Name: %s\n",currMacroName);
                currentMacro = addMacroToNode(&macroHeadList,currMacroName);
            }
        }


    }
    fclose(fileAs);
    fclose(fileAm);
    return(1);
}