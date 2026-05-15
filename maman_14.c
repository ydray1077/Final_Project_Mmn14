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

int main(int argc, char *argv[]) {

    int index = 1;
    int hadAnyError = 0;
    int passZeroResult = 0;
    int firstPassResult = 0;
    int secondPassResult = 0;
    int outputResult = 0;
    int ic = 0;
    int dc = 0;
    CodeWord codeImage[MEMORY_SIZE] = {{0}};
    int dataImage[MEMORY_SIZE] = {0};
    SymbolNode *symbolTable = NULL;
    ExternalRef *externalRefs = NULL;
    char *amFilename = NULL;
    if (argc < 2) {
        printf("Error (%d): no input file provided", NO_INPUT_FILE_PROVIDED);
        return NO_INPUT_FILE_PROVIDED;
    }
    /* TODO: להעתיק את הפונקציה שמטפלת בהוספת הסיומת| פתיחת הקובץ ב"כלים  */
    /* TODO:   ואז לעבור על המערך בעזרת לולאה, כאשר כל מחרוזת במערך מהווה קובץ אסמבלי ואז לקרוא לפונקציה שמטפלת בקדם אסמבלר */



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