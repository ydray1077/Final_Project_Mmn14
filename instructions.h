

#ifndef MAMAN_14_INSTRUCTIONS_H
#define MAMAN_14_INSTRUCTIONS_H

#ifndef INSTRUCTIONS_H
#define INSTRUCTIONS_H

/* DS that represent an instruction */
typedef struct {
    char *name;             /* name of the instruction */
    int opcode;             /* opcode of the instruction (0-15) */
    int funct;              /* function code (0-15) */
    int expected_operands;  /* how many operands needed, 2 maximum */
} commandDef;

/* declaration of global variables */
extern const int NUM_COMMANDS;
extern const commandDef commands_table[16];

/* פונקציה שמקבלת שם פקודה ומחזירה מצביע אליה (או NULL אם לא נמצאה) */
const commandDef* get_command(const char *name);

#endif

#endif /*MAMAN_14_INSTRUCTIONS_H*/