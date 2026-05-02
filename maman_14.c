#include <stdio.h>
#include <stdlib.h>
#include "utils.h"
#include "errors_messages.h"
#include "pre_assembler.h"

int main(int argc, char *argv[]) {

    int index = 1;
    int passZeroResult = 0;
    int hadAnyError = 0;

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