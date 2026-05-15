#ifndef MAMAN_14_EXTERNAL_REFS_H
#define MAMAN_14_EXTERNAL_REFS_H

/* a record of one external symbol use - for building the .ext file. */
typedef struct ExternalRef {
    char *name;
    int address;
    struct ExternalRef *next;
} ExternalRef;

/* add a new external ref to the start of the list. return NULL on alloc fail. */
ExternalRef* add_external_ref(ExternalRef **head, const char *name, const int address);

/* free all nodes in the list, with the names inside them. */
void free_external_refs(ExternalRef *head);

#endif /* MAMAN_14_EXTERNAL_REFS_H */
