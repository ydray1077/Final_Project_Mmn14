#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "macro_queues.h"

MacroNode* addMacroToNode(MacroNode **head, char *name) {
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

void addLineToMacroNode(MacroNode *currMacro, char *line) {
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

    MacroNode* findMacroWithName(MacroNode *head, char *name) {
        MacroNode *p = head;
        while (p != NULL) {
            if (strcmp(p->macroName,name) == 0) {
                return p;
            }
            p = p->next;
        }
    return NULL;
    }

