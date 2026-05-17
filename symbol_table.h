#ifndef MAMAN_14_SYMBOL_TABLE_H
#define MAMAN_14_SYMBOL_TABLE_H

/* the type of a symbol in the table. */
typedef enum { SYM_CODE, SYM_DATA, SYM_ENTRY, SYM_EXTERNAL} SymbolType;

/* one node in the symbol table linked list. */
typedef struct SymbolNode {
    char *name;                  /* the label name (dynamically allocated). */
    int value;                   /* the address or offset associated with the symbol. */
    SymbolType type;             /* SYM_CODE, SYM_DATA, SYM_ENTRY or SYM_EXTERNAL. */
    struct SymbolNode *next;     /* next node in the linked list. */
} SymbolNode;


/* add a new symbol to the head of the list. */
/* return pointer to the new node, or NULL if the name already exists or alloc failed. */
SymbolNode* add_symbol(SymbolNode **head, const char *name, int value, SymbolType type);

/* search a symbol by name in the list. return its node, or NULL if not found. */
SymbolNode* find_symbol(SymbolNode *head, const char *name);

/* free all symbol nodes and their allocated names. */
void free_symbol_table(SymbolNode *head);

/* add finalIC to the value of every SYM_DATA in the table. */
/* called at end of first pass to make data offsets into absolute addresses. */
void update_data_symbols(SymbolNode *head, int finalIC);

#endif /*MAMAN_14_SYMBOL_TABLE_H*/