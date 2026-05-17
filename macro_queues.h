

#ifndef MACRO_QUEUES_H
#define MACRO_QUEUES_H

/* one line of a macro body. */
typedef struct MacroLine {
    char *lineContent;          /* the full text of the line including newline. */
    struct MacroLine *next;     /* next line in the macro body. */
} MacroLine;

/* one macro in the macros list. */
typedef struct MacroNode {
    char *macroName;            /* the macro name as written after 'mcro'. */
    MacroLine *lineHead;        /* head of the list of lines that make up the macro body. */
    struct MacroNode *next;     /* next macro in the macros list. */
}  MacroNode;

/* add a new macro node to the head of the list. */
/* return pointer to the new node, or NULL if alloc failed. */
MacroNode* add_macro_to_node(MacroNode **head,char *macroName);

/* add one line to the end of the body of currMacro. */
void add_line_to_macro_node(MacroNode *currMacro, char *content);

/* find a macro by name in the list. return its node, or NULL if not found. */
MacroNode* find_macro_with_name(MacroNode *head, char *name);

/* free all macros and the lines inside them. */
void free_macro_list(MacroNode *head);

#endif
