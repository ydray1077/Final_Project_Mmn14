#ifndef MAMAN_14_CODE_WORD_H
#define MAMAN_14_CODE_WORD_H

/* a code word of 12 bit in the imaginary machine.
 * value hold the full 12 bits of content (0..0xFFF). this is the same
 * number that will be print to the .ob file.
 * are hold the letter that say what is the relocation type of the word:
 *'A' - absolute (number that not change in linking)
 *'R' - relocatable (local symbol, change when program load)
 *'E' - external (symbol from other file, write to .ext)
 */
typedef struct {
    int value;
    char are;
} CodeWord;

/* small helpers to change ARE between letter and number form.
 * we don't use them for the word encoding (because ARE is not inside
 * the 12 bits). they are here only in case some internal logic want
 * a number form of the ARE. safe to ignore them.
 */
int are_char_to_bits(const char are);
char are_bits_to_char(const int bits);

#endif /* MAMAN_14_CODE_WORD_H */