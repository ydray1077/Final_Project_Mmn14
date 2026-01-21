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

