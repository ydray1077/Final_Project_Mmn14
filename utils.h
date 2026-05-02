

#ifndef UTILS_H
#define UTILS_H
int open_files(const char *fileName, FILE **asFile, FILE **amFile);

/*return 1 if the line is empty or it is a comment, else it's return 0*/
int is_empty_or_comment(char *line);

/* check if the given name is valid for creating a macro or a label.
   allowUnderscore=1: '_' is permitted (for macro names).
   allowUnderscore=0: '_' is not permitted (for label names). */
int is_legal_macro_or_label_name(const char *name, const int allowUnderscore);

/* determine the adressing mode of the operand */
int determine_addressing_mode(char *operand);
#endif
