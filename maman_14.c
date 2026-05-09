#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"
#include "errors_messages.h"
#include "pre_assembler.h"
#include "first_pass.h"
#include "symbol_table.h"

int main(int argc, char *argv[]) {

    int index = 1;
    int hadAnyError = 0;
    int passZeroResult = 0;
    int firstPassResult = 0;
    int ic = 0;
    int dc = 0;
    int codeImage[MEMORY_SIZE] = {0};
    int dataImage[MEMORY_SIZE] = {0};
    SymbolNode *symbolTable = NULL;
    char *amFilename = NULL;
    if (argc < 2) {
        printf("Error (%d): no input file provided", NO_INPUT_FILE_PROVIDED);
        return NO_INPUT_FILE_PROVIDED;
    }
    /* TODO: להעתיק את הפונקציה שמטפלת בהוספת הסיומת| פתיחת הקובץ ב"כלים  */
    /* TODO:   ואז לעבור על המערך בעזרת לולאה, כאשר כל מחרוזת במערך מהווה קובץ אסמבלי ואז לקרוא לפונקציה שמטפלת בקדם אסמבלר */



    for (; index < argc; index++) {
        printf("Working on file %s\n", argv[index]);

        passZeroResult = pre_assembler(argv[index]);

        if (passZeroResult != 1) {
            printf("Error (Code %d): Failing to process file %s in pre_assembler. Skipping to next file.\n",
                   passZeroResult, argv[index]);
            hadAnyError = 1;
            continue;
        }

    }
    return hadAnyError ? 1 : 0;
    printf("hello");
}