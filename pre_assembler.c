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

int pre_assembler(char *filename) {

    FILE *fileAs = NULL, *fileAm = NULL;
    char *asName, *amName;
    char line[MAX_LINE_LEN];
    char tempLine[MAX_LINE_LEN];
    char *currMacroName;
    char *word;
    int isMacro = 0;

    if (!OpenFiles(filename,&fileAs,&fileAm)) return 0;

    /* prepare the name of the files from main*/

    asName = (char *)malloc(strlen(filename) + 4);
    amName = (char *)malloc(strlen(filename) + 4);

    if (asName == NULL || amName == NULL) {
        printf("Error allocating memory for asName/amName\n");
        free (asName); free (amName);
        return(0);

    }

    strcpy(asName, filename);
    strcat(asName, ".as");

    strcpy(amName, filename);
    strcat(amName, ".am");

    fileAs = fopen(asName, "r");
    if (fileAs == NULL) {
        printf("Error opening file %s.\n",amName);
        free(asName); free(amName);
        return(0);
    }

    fileAm = fopen(amName, "w");
    if (fileAm == NULL) {
        printf("Error creating file %s.\n",amName);
        fclose(fileAs);
        free(asName); free(amName);
        return(0);
    }

    /*scanning file loop*/

    while (fgets(line, MAX_LINE_LEN, fileAs) != NULL) {


        /*cutting words from the whole line by "white" chars*/
        strcpy(tempLine, line);
        word = strtok(tempLine, " \t\n");

        /*check if the word is a macro*/
        if (word != NULL && strcmp(word, "mcro") == 0) {
            isMacro = 1;
             currMacroName = strtok(NULL, " \t\n");
            printf("Macro Name: %s\n",currMacroName);
        }

    }
    fclose(fileAs);
    fclose(fileAm);
    free(asName); free(amName);
    return(1);
}