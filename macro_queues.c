#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "macro_queues.h"

MacroNode* add_macro_to_node(MacroNode **head, char *name) {
    MacroNode *newNode;
    newNode = (MacroNode *) malloc(sizeof(MacroNode));
    if (newNode == NULL) {
        printf("Error allocating memory for macro this node.\n");
        return NULL;
    }

    newNode->macroName = (char *)malloc(strlen(name)+1);
    if (newNode->macroName == NULL) {
        printf("Error allocating memory for macro node.\n");
        free(newNode);
        return NULL;
    }
    strcpy(newNode->macroName, name);


    newNode->lineHead = NULL;

    newNode -> next = *head;
    *head = newNode;

    return newNode;


}

void add_line_to_macro_node(MacroNode *currMacro, char *line) {
    MacroLine *newLine;
    MacroLine *p;

    if (currMacro == NULL) {
        return;
    }
    newLine = (MacroLine *) malloc(sizeof(MacroLine));
    if (newLine == NULL) {
        printf("Error allocating memory for macro line.\n");
        return;
    }


    newLine -> lineContent = (char *)malloc(strlen(line)+1);
    if (newLine -> lineContent == NULL) {
        printf("Error allocating memory for macro line content.\n");
        free(newLine);
        return;
    }
    strcpy(newLine->lineContent, line);

    newLine->next = NULL;

    if (currMacro -> lineHead == NULL) {
        currMacro -> lineHead = newLine;
    }
    else {
        p = currMacro -> lineHead;
        while (p -> next != NULL) {
            p = p -> next;
        }
        p -> next = newLine;
    }
}

    MacroNode* find_macro_with_name(MacroNode *head, char *name) {
        MacroNode *p = head;
        while (p != NULL) {
            if (strcmp(p->macroName,name) == 0) {
                return p;
            }
            p = p->next;
        }
    return NULL;
    }

void free_macro_list(MacroNode *head) {
    MacroNode *currMacro = head;
    MacroNode *tempMacro;
    MacroLine *currLine;
    MacroLine *tempLine;

    while (currMacro != NULL) {
        /* free the list of current macro lines */
        currLine = currMacro->lineHead;
        while (currLine != NULL) {
            tempLine = currLine;
            currLine = currLine->next;

            /* free the string that keep the line content  */
            free(tempLine->lineContent);
            /* free the datastructure of the line */
            free(tempLine);
        }

        /* free the macro name */
        free(currMacro->macroName);

        /* keeping next macro before relasing the current one */
        tempMacro = currMacro;
        currMacro = currMacro->next;

        /* free the data structure of the macro */
        free(tempMacro);
    }
}