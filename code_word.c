#include "code_word.h"

/* ARE כתו → ARE כ-2 ביט. ערך ברירת מחדל 0 (Absolute) על קלט לא חוקי. */
int are_char_to_bits(const char are) {
    switch (are) {
        case 'A': return 0;   /* 00 */
        case 'E': return 1;   /* 01 */
        case 'R': return 2;   /* 10 */
        default:  return 0;   /* safe fallback */
    }
}

char are_bits_to_char(const int bits) {
    switch (bits & 0x3) {
        case 0: return 'A';
        case 1: return 'E';
        case 2: return 'R';
        default: return 'A';  /* two bits on (11) isn't legal, return default */
    }
}

/* take 10 bits content + ARE char and build the 12 bits word.
* the 10 bits go to the upper part, the 2 ARE bits to the lower part.
*/
