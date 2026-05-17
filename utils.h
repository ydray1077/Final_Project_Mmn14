/*
 * utils.h
 * Contains utility function prototypes for file handling, text processing, 
 * and input validation used throughout the assembler phases.
 */

#ifndef UTILS_H
#define UTILS_H

/*
 * open_files
 * Opens the .as file for reading and the .am file for writing.
 * Returns 1 on success, 0 on failure. Errors are printed inside the function.
 */
int open_files(const char *fileName, FILE **asFile, FILE **amFile);

/* return 1 if the line is empty or it is a comment, 0 otherwise. */
int is_empty_or_comment(char *line);

/*
 * is_legal_macro_or_label_name
 * Checks if the given name is valid for a macro or a label.
 * allowUnderscore = 1 permits '_' (for macro names). allowUnderscore = 0 forbids it (for labels).
 * Returns VALID_NAME on success, or an error code from errors_messages.h on failure.
 */
int is_legal_macro_or_label_name(const char *name,  int allowUnderscore);

/*
 * determine_addressing_mode
 * Finds the addressing mode of the operand based on its syntax.
 * Returns MODE_IMMEDIATE, MODE_DIRECT, MODE_RELATIVE or MODE_REGISTER.
 */
int determine_addressing_mode(char *operand);

#endif
