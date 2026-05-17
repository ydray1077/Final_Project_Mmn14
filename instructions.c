

#include "instructions.h"
#include <string.h>
#include <stddef.h>

/* the exact number of instructions in the table. */
const int NUM_COMMANDS = 16;

/*  the complete dictionary of assembly instructions */
const commandDef commandsTable[16] = {
    { "mov",   0,  0,  2,  M_IMM | M_DIR | M_REG, M_DIR | M_REG },
    { "cmp",   1,  0,  2,  M_IMM | M_DIR | M_REG, M_IMM | M_DIR | M_REG },
    { "add",   2, 10,  2,  M_IMM | M_DIR | M_REG, M_DIR | M_REG },
    { "sub",   2, 11,  2,  M_IMM | M_DIR | M_REG, M_DIR | M_REG  },
    { "lea",   4,  0,  2,  M_DIR,M_DIR | M_REG },
    { "clr",   5, 10,  1,  0,M_DIR | M_REG },
    { "not",   5, 11,  1,  0,M_DIR | M_REG  },
    { "inc",   5, 12,  1,  0,M_DIR | M_REG },
    { "dec",   5, 13,  1,  0,M_DIR | M_REG },
    { "jmp",   9, 10,  1,  0,M_DIR | M_REL },
    { "bne",   9, 11,  1,  0,M_DIR | M_REL},
    { "jsr",   9, 12,  1,  0,M_DIR | M_REL},
    { "red",  12,  0,  1,  0,M_DIR | M_REG },
    { "prn",  13,  0,  1,  0,M_IMM | M_DIR | M_REG  },
    { "rts",  14,  0,  0,  0,0 },
    { "stop", 15,  0,  0,  0,0 }
};

/* search a command in the table by name. return pointer to its def, or NULL if not found. */
const commandDef* get_command(const char *name) {
    int cmdIndex;        /* iterator over the commands table. */

    for (cmdIndex = 0; cmdIndex < NUM_COMMANDS; cmdIndex++) {
        if (strcmp(name, commandsTable[cmdIndex].name) == 0) {
            return &commandsTable[cmdIndex]; /* return pointer to the instruction */
        }
    }
    return NULL; /* instruction not found */
}

int is_mode_allowed(const int allowedModesMask, const int mode) {
    return  (allowedModesMask & (1 << mode));
}
