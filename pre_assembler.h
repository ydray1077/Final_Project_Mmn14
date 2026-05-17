
#ifndef PRE_ASSEMBLER_H
#define PRE_ASSEMBLER_H

/* run the pre-assembler stage on filename.as. */
/* expands macros and writes the result to filename.am. */
/* return 1 if ok, or an error code from errors_messages.h on failure. */
int pre_assembler(const char *filename);

/* return 1 if the line is empty or starts with ';' (comment line), 0 otherwise. */
int is_empty_or_comment(char *line);

#endif
