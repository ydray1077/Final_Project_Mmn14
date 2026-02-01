

#ifndef UTILS_H
#define UTILS_H
int OpenFiles(const char *file_name, FILE **p_as, FILE **p_am);

/*return 1 if the line is empty or it is a comment, else it's return 0*/
int IsEmptyOrComment(char *line);
#endif
