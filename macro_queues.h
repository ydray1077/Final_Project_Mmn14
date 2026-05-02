

#ifndef MACRO_QUEUES_H
#define MACRO_QUEUES_H

/* Data structure to hold the lines of a macro */
typedef struct MacroLine {
    char *lineContent;
    struct MacroLine *next;
} MacroLine;

typedef struct MacroNode {
    char *macroName;
    MacroLine *lineHead;
    struct MacroNode *next;
}  MacroNode;

MacroNode* add_macro_to_node(MacroNode **head,char *macroName);

void add_line_to_macro_node(MacroNode *currMacro, char *content);

MacroNode* find_macro_with_name(MacroNode *head, char *name);
void free_macro_list(MacroNode *head);

#endif
