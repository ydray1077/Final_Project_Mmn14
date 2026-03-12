

#ifndef MAMAN_14_ERRORS_MESSAGES_H
#define MAMAN_14_ERRORS_MESSAGES_H
#define NO_INPUT_FILE_PROVIDED      1       /* maman_14.c - main() */
#define COUlD_NOT_OPEN_PROJECT_FILES     2
#define MACRO_NAME_NOT_FOUND        3 /* pre_assembler.c - pre_assembler() */
#define MACRO_NAME_ALREADY_EXISTS    4 /* pre_assembler.c - pre_assembler() */

#define VALID_NAME                       0  /* utils.c - pre_assembler()*/
#define NAME_IS_EMPTY                    5  /* utils.c - pre_assembler()*/
#define NAME_NOT_START_WITH_LETTER        6  /* utils.c - pre_assembler()*/
#define NAME_CONTAINS_INVALID_CHARS      7  /* utils.c - pre_assembler()*/
#define NAME_IS_REGISTER                 8  /* utils.c - pre_assembler()*/
#define NAME_IS_COMMAND                  9  /* utils.c - pre_assembler()*/
#define NAME_IS_DIRECTIVE                10 /* utils.c - pre_assembler()*/
#define NAME_IS_MACRO_KEYWORD            11 /* utils.c - pre_assembler()*/
#define LABEL_ALREADY_EXISTS		     12
#define LABEL_TOO_LONG                   13
#define INVALID_DATA_PARAMETERS          14
#endif /*MAMAN_14_ERRORS_MESSAGES_H */