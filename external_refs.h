#ifndef MAMAN_14_EXTERNAL_REFS_H
#define MAMAN_14_EXTERNAL_REFS_H

/* a record of one use of an external symbol in the code.
 * we need this for building the .ext file - for every external symbol,
 * we write one line for every address that use it as operand.
 */
typedef struct ExternalRef {
    char *name;
    int address;
    struct ExternalRef *next;
} ExternalRef;

/* add a new external ref to the start of the list.
 * return pointer to the new node, or NULL if memory alloc failed.
 */
ExternalRef* add_external_ref(ExternalRef **head, const char *name, const int address);

/* free all nodes in the list, with the names inside them. */
void free_external_refs(ExternalRef *head);

#endif /* MAMAN_14_EXTERNAL_REFS_H */
