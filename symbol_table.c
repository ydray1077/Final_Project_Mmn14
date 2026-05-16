#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "symbol_table.h"


SymbolNode* add_symbol(SymbolNode **head, const char *name,const int value, const SymbolType type) {
    SymbolNode *newNode;        /* the new symbol node we allocate. */

    /* duplicate check as duplicate names are not allowed */
    if (find_symbol(*head, name) != NULL) {
        return NULL;
    }

    /* allocating memory for the new symbol, with a safety check */
    newNode = (SymbolNode *) malloc(sizeof(SymbolNode));
    if (newNode == NULL) {
        printf("Error allocating memory for symbol node.\n");
        return NULL;
    }

    /* allocating memory for the symbol name, with a safety check */
    newNode->name = (char *)malloc(strlen(name)+1);
    if (newNode->name == NULL) {
        printf("Error allocating memory for symbol name.\n");
        free(newNode);
        return NULL;
    }

    strcpy(newNode->name, name);
    newNode->value = value;
    newNode->type = type;

    /* link the node to the head of the list */
    newNode->next = *head;
    *head = newNode;


    return newNode;

}

SymbolNode* find_symbol(SymbolNode *head, const char *name) {
    SymbolNode *currSymbol   = head;        /* iterator over the symbol table. */

    /* Search for the symbol in the symbol table */
    while (currSymbol != NULL) {
        if (strcmp(currSymbol->name, name) == 0) {
            return currSymbol; /* Symbol found */
        }
        currSymbol = currSymbol->next;
    }
    return NULL; /* in case it is not found */

}

/* free all symbol nodes and their allocated names, from the most recent to the oldest entry*/
void free_symbol_table(SymbolNode *head) {
    SymbolNode *currSymbol = head;          /* iterator over the table. */
    SymbolNode *tempSymbol;                 /* keeps current node so we can advance before freeing. */

    while (currSymbol != NULL) {
        tempSymbol = currSymbol;
        currSymbol = currSymbol->next;

        free(tempSymbol->name);
        free(tempSymbol);
    }
}

/* updates the addresses of all data symbols at the end of the first pass. */
void update_data_symbols(SymbolNode *head, int finalIC) {
    SymbolNode *current = head;             /* iterator over the table. */

    while (current != NULL) {
        if (current->type == SYM_DATA) {
            current->value += finalIC;
        }
        current = current->next;
    }
}
