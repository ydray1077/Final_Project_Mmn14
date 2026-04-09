

#ifndef UTILS_H
#define UTILS_H
int OpenFiles(const char *file_name, FILE **as_file, FILE **am_file);

/*return 1 if the line is empty or it is a comment, else it's return 0*/
int IsEmptyOrComment(char *line);

/* check if the given name is valid for creating a macro */
int IsLegalMacroOrLabelName(const char *name);

/* determine the adressing mode of the operand */
int determineAddressingMode(char *operand);
#endif
