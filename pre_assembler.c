#include <stdio.h>
#include "pre_assembler.h"
#include <string.h>
#include <stdlib.h>

#include "errors_messages.h"
#include "macro_queues.h"
#include "utils.h"

#define MAX_LINE_LEN 82



int pre_assembler(const char *filename) {

    FILE *fileAs = NULL, *fileAm = NULL;     /* input .as and output .am file handles. */
    char line[MAX_LINE_LEN];                 /* fgets buffer for one line of input. */
    char tempLine[MAX_LINE_LEN];             /* working copy of line, used because strtok overwrites it. */
    char *currMacroName;                     /* name of the macro currently being defined. */
    char *word;                              /* first token of the current line. */
    int isMacro = 0;                         /* flag: 1 if we are inside a mcro/mcroend block. */

    MacroNode *macroHeadList = NULL;         /* head of the macro definitions list built during this pass. */
    MacroNode *currentMacro = NULL;          /* the macro that is currently being filled with lines. */
    MacroNode *foundMacro = NULL;            /* the macro to expand when a regular line is actually a macro call. */
    MacroLine *lineAssistant = NULL;         /* iterator over the lines of a macro during expansion. */



    /* return an error message if file doesn't open correctly */
    if (!open_files(filename,&fileAs,&fileAm)) return 0;


    /*scanning file loop - read file line by line and parse macros and expand them*/
    while (fgets(line, MAX_LINE_LEN, fileAs) != NULL) {

        /* skip the line in the file if it is an empty line or a comment*/
        if (is_empty_or_comment(line) == 1) continue;

        /*cutting words from the whole line by "white" chars*/
        strcpy(tempLine, line);
        word = strtok(tempLine, " \t\r\n");

        /*check if the word is a macro*/
        if (word != NULL && strcmp(word, "mcro") == 0) {
            int errorCode;

            isMacro = 1;
            currMacroName = strtok(NULL, " \t\r\n");

            /*check if the macro name isn't empty*/
            if (currMacroName != NULL) {
                errorCode = is_legal_macro_or_label_name(currMacroName, 1);
                if (errorCode != VALID_NAME) {
                    printf("Error in file %s: Invalid macro name '%s'. ", filename, currMacroName);
                    switch (errorCode) {
                        case NAME_NOT_START_WITH_LETTER:
                            printf("Name must start with a letter.\n"); break;
                        case NAME_CONTAINS_INVALID_CHARS:
                            printf("Name contains invalid characters (only letters and digits allowed).\n"); break;
                        case NAME_IS_REGISTER:
                            printf("Name cannot be a saved register (r0-r7).\n"); break;
                        case NAME_IS_COMMAND:
                            printf("Name cannot be a saved command.\n"); break;
                        case NAME_IS_DIRECTIVE:
                            printf("Name cannot be a saved directive.\n"); break;
                        case NAME_IS_MACRO_KEYWORD:
                            printf("Name cannot be a macro keyword.\n"); break;
                        default:
                            printf("Unknown naming error.\n"); break;
                    }

                    free_macro_list(macroHeadList);
                    fclose(fileAs);
                    fclose(fileAm);
                    remove(strcat(strcpy(tempLine,filename),".am"));
                    return errorCode;
                }


                /*search if there is already a macro with this name */
                if (find_macro_with_name(macroHeadList,currMacroName) != NULL) {
                    printf("Error: macro %s already exists in file %s \n",currMacroName,filename);
                    free_macro_list(macroHeadList);
                    fclose(fileAs);
                    fclose(fileAm);
                    remove(strcat(strcpy(tempLine,filename),".am"));
                    return MACRO_NAME_ALREADY_EXISTS;
                }

                currentMacro = add_macro_to_node(&macroHeadList,currMacroName);
            }
            else{

                printf("Error: macro name not found in file %s \n",filename);
                free_macro_list(macroHeadList);
                fclose(fileAs);
                fclose(fileAm);
                remove(strcat(strcpy(tempLine,filename),".am"));
                return MACRO_NAME_NOT_FOUND;
            }



        }

        /*check if the word is a closure of macro*/
        else if (word != NULL && strcmp(word, "mcroend") == 0) {
            isMacro = 0;
            currentMacro = NULL;
        }
        /* add the macro line to the datastructure*/
        else if (isMacro) {
            if (currentMacro != NULL)
                add_line_to_macro_node(currentMacro, line);
                }

        else {
            if (word!= NULL)
                foundMacro = find_macro_with_name(macroHeadList,word);
            else
                foundMacro = NULL;

            if (foundMacro != NULL) {
                /* macro call detected - write all lines of the macro to .am instead of the call line. */
                lineAssistant = foundMacro -> lineHead;
                while (lineAssistant != NULL) {
                    fprintf(fileAm, "%s", lineAssistant -> lineContent);
                    lineAssistant = lineAssistant -> next;
                }
            }
            else {
                /*the line isn't a macro*/
                fprintf(fileAm, "%s", line);
            }
        }



    }
    free_macro_list(macroHeadList);
    fclose(fileAs);
    fclose(fileAm);
    return(1);
}
