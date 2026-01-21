
#ifndef MAMAN_14_MACRO_QUEUES_H
#define MAMAN_14_MACRO_QUEUES_H

#endif

typedef struct MacroLine {
    char *lineContent;
    struct MacroLine *next;
} MacroLine;

typedef struct MacroNode {
    char *macroName;
    MacroLine *lineHead;
    struct MacroNode *next;
}  MacroNode;

MacroNode* addMacroToNode(MacroNode **head,char *macroName);

void addLineToMacro(MacroNode *macro, char *content);