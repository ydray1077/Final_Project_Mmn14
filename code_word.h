#ifndef MAMAN_14_CODE_WORD_H
#define MAMAN_14_CODE_WORD_H

/* a 12 bit machine word - value is the 12 bits, are is the ARE letter ('A'/'R'/'E'). */
typedef struct {
    int value;
    char are;
} CodeWord;

/* helpers to change ARE between letter and number form. */
int are_char_to_bits(const char are);
char are_bits_to_char(const int bits);

#endif /* MAMAN_14_CODE_WORD_H */