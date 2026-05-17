#ifndef MAMAN_14_CODE_WORD_H
#define MAMAN_14_CODE_WORD_H

/* a 12 bit machine word. */
/* value holds the 12 bit content that goes to the .ob file. */
/* are holds the ARE letter ('A'/'R'/'E') used for the .ob and .ext columns. */
typedef struct {
    int value;          /* the 12 bit content (0..0xFFF). */
    char are;           /* the relocation type letter: 'A', 'R' or 'E'. */
} CodeWord;

/* change ARE letter ('A'/'R'/'E') to its 2 bit form (0/2/1). */
/* return 0 for any unknown letter as a safe default. */
int are_char_to_bits(const char are);

/* change ARE 2 bit form (0/2/1) to its letter ('A'/'R'/'E'). */
/* return 'A' for any unknown value as a safe default. */
char are_bits_to_char(const int bits);

#endif /* MAMAN_14_CODE_WORD_H */