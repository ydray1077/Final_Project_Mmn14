#ifndef MAMAN_14_EXTERNAL_REFS_H
#define MAMAN_14_EXTERNAL_REFS_H

/* one node in the external refs list - records that an external symbol is used at some address. */
/* the list is used to build the .ext file: one line for every record. */
typedef struct ExternalRef {
    char *name;                  /* the external symbol name (dynamically allocated). */
    int address;                 /* the address in the code image where the symbol is used. */
    struct ExternalRef *next;    /* next ref in the linked list. */
} ExternalRef;

/* add a new external ref to the head of the list. */
/* the name string is copied, so the caller can free its own copy. */
/* return pointer to the new node, or NULL if alloc failed. */
ExternalRef* add_external_ref(ExternalRef **head, const char *name, const int address);

/* free all nodes in the list, with the names inside them. */
void free_external_refs(ExternalRef *head);

#endif /* MAMAN_14_EXTERNAL_REFS_H */
