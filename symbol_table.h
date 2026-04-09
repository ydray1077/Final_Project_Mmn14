
#ifndef MAMAN_14_SYMBOL_TABLE_H
#define MAMAN_14_SYMBOL_TABLE_H

typedef enum { SYM_CODE, SYM_DATA, SYM_ENTRY, SYM_EXTERNAL} SymbolType;

typedef struct SymbolNode {
    char *name;
    int value;
    SymbolType type;
    struct SymbolNode *next;
} SymbolNode;


SymbolNode* addSymbol(SymbolNode **head, const char *name, int value, SymbolType type);

SymbolNode* findSymbol(SymbolNode *head, const char *name);

void freeSymbolTable(SymbolNode *head);

void updateDataSymbols(SymbolNode *head, int finalIC);

#endif /*MAMAN_14_SYMBOL_TABLE_H*/