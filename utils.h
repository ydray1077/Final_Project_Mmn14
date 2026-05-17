#ifndef UTILS_H
#define UTILS_H

/* open the .as file for reading and the .am file for writing. */
/* return 1 on success, 0 on failure. errors are printed inside. */
int open_files(const char *fileName, FILE **asFile, FILE **amFile);

/* return 1 if the line is empty or it is a comment, 0 otherwise. */
int is_empty_or_comment(char *line);

/* check if the given name is valid for a macro or a label. */
/* allowUnderscore=1 permits '_' (for macros). allowUnderscore=0 forbids it (for labels). */
/* return VALID_NAME on success, or an error code from errors_messages.h on failure. */
int is_legal_macro_or_label_name(const char *name,  int allowUnderscore);

/* find the addressing mode of the operand based on its first chars. */
/* return MODE_IMMEDIATE, MODE_DIRECT, MODE_RELATIVE or MODE_REGISTER. */
int determine_addressing_mode(char *operand);

#endif
