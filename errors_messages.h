/*
 * errors_messages.h
 * Defines all error codes used for error handling across the different
 * phases of the assembler (pre-assembler, first pass, second pass).
 */

#ifndef MAMAN_14_ERRORS_MESSAGES_H
#define MAMAN_14_ERRORS_MESSAGES_H

/* General / File errors */
#define NO_INPUT_FILE_PROVIDED      1       /* maman_14.c - main() */
#define COUlD_NOT_OPEN_PROJECT_FILES     2

/* Pre-Assembler errors */
#define MACRO_NAME_NOT_FOUND        3 /* pre_assembler.c - pre_assembler() */
#define MACRO_NAME_ALREADY_EXISTS    4 /* pre_assembler.c - pre_assembler() */

/* Naming and Syntax Validation errors */
#define VALID_NAME                       0  /* utils.c - pre_assembler()*/
#define NAME_IS_EMPTY                    5  /* utils.c - pre_assembler()*/
#define NAME_NOT_START_WITH_LETTER        6  /* utils.c - pre_assembler()*/
#define NAME_CONTAINS_INVALID_CHARS      7  /* utils.c - pre_assembler()*/
#define NAME_IS_REGISTER                 8  /* utils.c - pre_assembler()*/
#define NAME_IS_COMMAND                  9  /* utils.c - pre_assembler()*/
#define NAME_IS_DIRECTIVE                10 /* utils.c - pre_assembler()*/
#define NAME_IS_MACRO_KEYWORD            11 /* utils.c - pre_assembler()*/
#define LABEL_ALREADY_EXISTS		     12 /* first_pass.c - parse_instruction()*/
#define LABEL_TOO_LONG                   13 /* first_pass.c - parse_instruction()*/
#define INVALID_DATA_PARAMETERS          14

/* Second Pass / Entry & Extern errors */
#define ENTRY_SYMBOL_NOT_FOUND           15  /* .entry refers to symbol that not in table */
#define ENTRY_ON_EXTERNAL                16  /* .entry on a symbol that is also .extern */
#define ENTRY_NO_OPERAND                 17  /* .entry without label after it */
#define SYMBOL_NOT_FOUND_IN_OPERAND      18  /* operand label not in symbol table */
#define RELATIVE_ON_EXTERNAL             19  /* relative addressing (%) on external symbol */

#endif /*MAMAN_14_ERRORS_MESSAGES_H */