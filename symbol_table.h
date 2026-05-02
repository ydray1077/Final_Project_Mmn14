
#ifndef MAMAN_14_SYMBOL_TABLE_H
#define MAMAN_14_SYMBOL_TABLE_H

typedef enum { SYM_CODE, SYM_DATA, SYM_ENTRY, SYM_EXTERNAL} SymbolType;

typedef struct SymbolNode {
    char *name;
    int value;
    SymbolType type;
    struct SymbolNode *next;
} SymbolNode;


SymbolNode* add_symbol(SymbolNode **head, const char *name, int value, SymbolType type);

SymbolNode* find_symbol(SymbolNode *head, const char *name);

void free_symbol_table(SymbolNode *head);

void update_data_symbols(SymbolNode *head, int finalIC);

#endif /*MAMAN_14_SYMBOL_TABLE_H*/