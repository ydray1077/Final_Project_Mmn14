
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "external_refs.h"

/* add a new external ref to the start of the list. */
ExternalRef* add_external_ref(ExternalRef **head, const char *name, const int address) {
    ExternalRef *newRef = (ExternalRef *) malloc(sizeof(ExternalRef));  /* the new ref node we allocate. */
    if (newRef == NULL) {
        printf("Error allocating memory for external reference node.\n");
        return NULL;
    }

    newRef->name = (char *)malloc(strlen(name) + 1);
    if (newRef->name == NULL) {
        printf("Error allocating memory for external reference name.\n");
        free(newRef);
        return NULL;
    }

    strcpy(newRef->name, name);
    newRef->address = address;
    newRef->next = *head;
    *head = newRef;

    return newRef;
}

/* free all the list and the names inside it, from the start to the end. */
void free_external_refs(ExternalRef *head) {
    ExternalRef *currRef = head;                /* iterator over the list. */

    while (currRef != NULL) {
        ExternalRef *tempRef = currRef;         /* keeps current node so we can advance before freeing. */
        currRef = currRef->next;

        free(tempRef->name);
        free(tempRef);
    }
}