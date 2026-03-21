#include <stdio.h>
#include "pre_assembler.h"
#include <string.h>
#include <stdlib.h>

#include "errors_messages.h"
#include "macro_queues.h"
#include "utils.h"

#define MAX_LINE_LEN 82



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

        /* skip the line in the file if it is an empty line or a comment*/
        if (IsEmptyOrComment(line) == 1) continue;

        /*cutting words from the whole line by "white" chars*/
        strcpy(tempLine, line);
        word = strtok(tempLine, " \t\n");

        /*check if the word is a macro*/
        if (word != NULL && strcmp(word, "mcro") == 0) {
            int errorCode;

            isMacro = 1;
             currMacroName = strtok(NULL, " \t\n");

            /*check if the macro name isn't empty*/
            if (currMacroName != NULL) {
                errorCode = IsLegalMacroOrLabelName(currMacroName);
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

                    freeMacroList(macroHeadList);
                    fclose(fileAs);
                    fclose(fileAm);
                    remove(strcat(strcpy(tempLine,filename),".am"));
                    return errorCode;
                }


                /*search if there is already a macro with this name */
                if (findMacroWithName(macroHeadList,currMacroName) != NULL) {
                    printf("Error: macro %s already exists in file %s \n",currMacroName,filename);
                    freeMacroList(macroHeadList);
                    fclose(fileAs);
                    fclose(fileAm);
                    remove(strcat(strcpy(tempLine,filename),".am"));
                    return MACRO_NAME_ALREADY_EXISTS;
                }
                printf("Macro Name: %s\n",currMacroName);
                currentMacro = addMacroToNode(&macroHeadList,currMacroName);
            }
            else{

                printf("Error: macro name not found in file %s \n",filename);
                freeMacroList(macroHeadList);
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
                addLineToMacroNode(currentMacro, line);
                }

        else {
            if (word!= NULL)
                foundMacro = findMacroWithName(macroHeadList,word);
            else
                foundMacro = NULL;

            if (foundMacro != NULL) {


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
    freeMacroList(macroHeadList);
    fclose(fileAs);
    fclose(fileAm);
    return(1);
}