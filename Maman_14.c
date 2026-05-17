#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"
#include "errors_messages.h"
#include "pre_assembler.h"
#include "first_pass.h"
#include "second_pass.h"
#include "external_refs.h"
#include "symbol_table.h"
#include "code_word.h"
#include "output.h"

/*
 * Maman 14 - assembler for an imaginary 12 bit machine.
 *
 * what the program does:
 * the program takes one or more .as source files and translates each to:
 *   - .am file  - the source after macro expansion (pre-assembler stage)
 *   - .ob file  - the machine code (instructions + data)
 *   - .ent file - symbols marked as entry (only if there  any)
 *   - .ext file - addresses that use external symbols (only if there any)
 *
 * the machine:
 * 4096 memory cells of 12 bits each. 16 commands. 8 registers (r0-r7).
 * 4 addressing modes: immediate (#), direct (label), relative (%), register.
 *
 * the modules:
 *   pre_assembler - reads .as, expands macros, writes .am
 *   first_pass    - reads .am, builds symbol table, fills code/data images
 *   second_pass   - reads .am again, resolves labels and ARE
 *   output        - writes the .ob/.ent/.ext files
 *
 * the main algorithm:
 *   for every input file we run pre_assembler -> first_pass -> second_pass -> output.
 *   if any stage fails on a file we skip to the next file. the program exits with
 *   code 1 in the end if there was at least one error, 0 if everything was clean.
 *
 * input:
 *   command line arguments - each is a file name without the .as extension.
 *   the program adds .as by itself when opening the source file.
 *
 * output:
 *   the generated files (.am, .ob, .ent, .ext) - written next to the source file.
 *   errors are printed to stdout with the line number.
 *
 * assumptions we made during the implementation:
 *   - macro definitions are correct (the booklet allow us to assume this).
 *   - labels before a directive are ignored (with a warning message).
 *   - immediate values fit in 12 bit two's complement (-2048..2047).
 *   - label name is up to 31 chars. macro name also up to 31 chars but '_' is allowed.
 *   - max line length is 80 chars. the buffer is 82 for the '\n' and '\0'.
 *
 * authors:
 *   Yonathann Dray - 332292788
 */

int main(int argc, char *argv[]) {

    int index = 1;                              /* current position in argv. starts at 1 to skip program name. */
    int hadAnyError = 0;                        /* set to 1 if any file had an error. controls the final exit code. */
    int passZeroResult = 0;                     /* return value of pre_assembler. */
    int firstPassResult = 0;                    /* return value of run_first_pass. */
    int secondPassResult = 0;                   /* return value of run_second_pass. */
    int outputResult = 0;                       /* return value of write_output_files. */
    int ic = 0;                                 /* final IC at end of first pass (code section size + INITIAL_IC). */
    int dc = 0;                                 /* final DC at end of first pass (data section size). */
    CodeWord codeImage[MEMORY_SIZE] = {{0}};    /* code section buffer, indexed by absolute address from INITIAL_IC. */
    int dataImage[MEMORY_SIZE] = {0};           /* data section buffer, indexed from 0. */
    SymbolNode *symbolTable = NULL;             /* head of the symbol table linked list for the current file. */
    ExternalRef *externalRefs = NULL;           /* head of the external refs list for the current file. */
    char *amFilename = NULL;                    /* the .am file name built from argv + ".am". freed each iteration. */
    if (argc < 2) {
        printf("Error (%d): no input file provided", NO_INPUT_FILE_PROVIDED);
        return NO_INPUT_FILE_PROVIDED;
    }


    for (; index < argc; index++) {
        printf("Working on file %s\n", argv[index]);

        /* reset state per file */
        symbolTable = NULL;
        externalRefs = NULL;
        ic = 0;
        dc = 0;
        memset(codeImage, 0, sizeof(codeImage));
        memset(dataImage, 0, sizeof(dataImage));

        /* pre-assembler level */
        passZeroResult = pre_assembler(argv[index]);
        if (passZeroResult != 1) {
            printf("Error (Code %d): Failing to process file %s in pre_assembler. Skipping to next file.\n",
                   passZeroResult, argv[index]);
            hadAnyError = 1;
            continue;
        }

        /* build .am filename for first pass input */
        amFilename = (char *)malloc(strlen(argv[index]) + 4);
        if (amFilename == NULL) {
            printf("Error: memory allocation failed for .am filename of %s\n", argv[index]);
            hadAnyError = 1;
            continue;
        }
        strcpy(amFilename, argv[index]);
        strcat(amFilename, ".am");

        /* first pass level */
        firstPassResult = run_first_pass(amFilename, &symbolTable, &ic, &dc, codeImage, dataImage);

        if (firstPassResult != 1) {
            printf("First pass failed for %s. Skipping to next file.\n", argv[index]);
            hadAnyError = 1;
            free(amFilename);
            free_symbol_table(symbolTable);
            continue;
        }

        /* second pass level */
        secondPassResult = run_second_pass(amFilename, symbolTable, ic, codeImage, &externalRefs);
        free(amFilename);

        if (secondPassResult != 1) {
            printf("Second pass failed for %s. Skipping to next file.\n", argv[index]);
            hadAnyError = 1;
            free_symbol_table(symbolTable);
            free_external_refs(externalRefs);
            continue;
        }

        /* write output files .ob / .ent / .ext */
        outputResult = write_output_files(argv[index], symbolTable, codeImage, ic,
                                          dataImage, dc, externalRefs);
        if (!outputResult) {
            printf("Output write failed for %s.\n", argv[index]);
            hadAnyError = 1;
        }

        /* clean per-file state */
        free_symbol_table(symbolTable);
        free_external_refs(externalRefs);
    }

    return hadAnyError ? 1 : 0;
}