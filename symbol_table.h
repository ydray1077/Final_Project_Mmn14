/*
 * symbol_table.h
 * Defines the data structures and function prototypes for managing the 
 * assembler's symbol table using a linked list.
 */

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


/*
 * add_symbol
 * Adds a new symbol to the head of the linked list.
 * Returns a pointer to the new node, or NULL if the name already exists or allocation failed.
 */
SymbolNode* add_symbol(SymbolNode **head, const char *name, int value, SymbolType type);

/*
 * find_symbol
 * Searches for a symbol by name in the list. 
 * Returns its node, or NULL if not found.
 */
SymbolNode* find_symbol(SymbolNode *head, const char *name);

/* free all symbol nodes and their allocated names. */
void free_symbol_table(SymbolNode *head);

/*
 * update_data_symbols
 * Adds finalIC to the value of every SYM_DATA in the table.
 * Called at the end of the first pass to make data offsets into absolute memory addresses.
 */
void update_data_symbols(SymbolNode *head, int finalIC);

#endif /*MAMAN_14_SYMBOL_TABLE_H*/