#include <stdio.h>
#include "utils.h"

#include <stdlib.h>
#include <string.h>

#include "errors_messages.h"
#define MAX_LINE_LEN 82


int OpenFiles(const char *file_name, FILE **p_as, FILE **p_am) {
    FILE *fileAs = NULL, *fileAm = NULL;
    char *asName, *amName;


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
    free(asName); free(amName);
    return(1);
}
