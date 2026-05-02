

#ifndef MAMAN_14_INSTRUCTIONS_H
#define MAMAN_14_INSTRUCTIONS_H

#ifndef INSTRUCTIONS_H
#define INSTRUCTIONS_H

/* Numbers that represents address modes */
#define MODE_IMMEDIATE  0   /* #value     */
#define MODE_DIRECT     1   /* label      */
#define MODE_RELATIVE   2   /* %label     */
#define MODE_REGISTER   3   /* rN         */

/* Bit masks for comparisons in the function   */
#define M_IMM  (1 << MODE_IMMEDIATE)
#define M_DIR  (1 << MODE_DIRECT)
#define M_REL  (1 << MODE_RELATIVE)
#define M_REG  (1 << MODE_REGISTER)

/* DS that represent an instruction */
typedef struct {
    char *name;             /* name of the instruction */
    int opcode;             /* opcode of the instruction (0-15) */
    int funct;              /* function code (0-15) */
    int expectedOperands;  /* how many operands needed, 2 maximum */
    int   allowedSrcModes;    /* bitmask of legal source addressing modes     */
    int   allowedDstModes;    /* bitmask of legal destination addressing modes*/
} commandDef;

/* declaration of global variables */
extern const int NUM_COMMANDS;
extern const commandDef commandsTable[16];

/* Function that receive a command name and return a pointer on her */
const commandDef* get_command(const char *name);


/* check if teh addressing mode is legal by "allowes_modes_mask" */
int is_mode_allowed(int allowedModesMask, int mode);

#endif

#endif /*MAMAN_14_INSTRUCTIONS_H*/