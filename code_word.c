#include "code_word.h"

/* ARE as char to ARE as 2 bits. if the char is not legal we return 0 as a safe default value.*/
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
