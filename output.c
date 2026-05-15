#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "output.h"
#include "first_pass.h"

/* write the .ob file - header (code count, data count) and one line per word. */
/* value is masked with 0xFFF so negatives print as 12 bit two's complement. */
static int write_ob_file(const char *baseFilename, CodeWord codeImage[], const int ic,
                         int dataImage[], const int dc) {
    char *obFilename;
    FILE *obFile;
    int addr;

    /* build the .ob filename: baseFilename + ".ob" */
    obFilename = (char *)malloc(strlen(baseFilename) + 4);
    if (obFilename == NULL) {
        printf("Error: memory allocation failed for .ob filename.\n");
        return 0;
    }
    strcpy(obFilename, baseFilename);
    strcat(obFilename, ".ob");

    obFile = fopen(obFilename, "w");
    if (obFile == NULL) {
        printf("Error: cannot create file %s.\n", obFilename);
        free(obFilename);
        return 0;
    }

    /* header: number of code words and number of data words */
    fprintf(obFile, "%d\t%d\n", ic - INITIAL_IC, dc);

    /* code section: each line has address, value and ARE letter */
    for (addr = INITIAL_IC; addr < ic; addr++) {
        fprintf(obFile, "%04d %03X %c\n",
                addr, codeImage[addr].value & 0xFFF, codeImage[addr].are);
    }

    /* data section: ARE is always 'A' for data words */
    for (addr = 0; addr < dc; addr++) {
        fprintf(obFile, "%04d %03X A\n", ic + addr, dataImage[addr] & 0xFFF);
    }

    fclose(obFile);
    free(obFilename);
    return 1;
}

/* write the .ext file - one line per external use. file is skipped if list is empty. */
static int write_ent_file(const char *baseFilename, SymbolNode *symTable) {
    char *entFilename;
    FILE *entFile;
    SymbolNode *curr;
    int hasEntries = 0;

    /* first pass on the table - check if there is any entry at all */
    for (curr = symTable; curr != NULL; curr = curr->next) {
        if (curr->type == SYM_ENTRY) {
            hasEntries = 1;
            break;
        }
    }

    if (!hasEntries) {
        return 1;   /* nothing to write - the file is not needed */
    }

    /* build the .ent filename: baseFilename + ".ent" */
    entFilename = (char *)malloc(strlen(baseFilename) + 5);
    if (entFilename == NULL) {
        printf("Error: memory allocation failed for .ent filename.\n");
        return 0;
    }
    strcpy(entFilename, baseFilename);
    strcat(entFilename, ".ent");

    entFile = fopen(entFilename, "w");
    if (entFile == NULL) {
        printf("Error: cannot create file %s.\n", entFilename);
        free(entFilename);
        return 0;
    }

    /* second pass on the table - write one line per entry symbol */
    for (curr = symTable; curr != NULL; curr = curr->next) {
        if (curr->type == SYM_ENTRY) {
            fprintf(entFile, "%s %04d\n", curr->name, curr->value);
        }
    }

    fclose(entFile);
    free(entFilename);
    return 1;
}

/* write the .ext file - one line per external reference.
 * format: name [space] address  (4 digit decimal)
 * if the externalRefs list is empty, the file is not created.
 */
static int write_ext_file(const char *baseFilename, ExternalRef *externalRefs) {
    char *extFilename;
    FILE *extFile;
    ExternalRef *curr;

    /* empty list - no file needed */
    if (externalRefs == NULL) {
        return 1;
    }

    /* build the .ext filename: baseFilename + ".ext" */
    extFilename = (char *)malloc(strlen(baseFilename) + 5);
    if (extFilename == NULL) {
        printf("Error: memory allocation failed for .ext filename.\n");
        return 0;
    }
    strcpy(extFilename, baseFilename);
    strcat(extFilename, ".ext");

    extFile = fopen(extFilename, "w");
    if (extFile == NULL) {
        printf("Error: cannot create file %s.\n", extFilename);
        free(extFilename);
        return 0;
    }

    /* write one line per external ref - name and the address that use it */
    for (curr = externalRefs; curr != NULL; curr = curr->next) {
        fprintf(extFile, "%s %04d\n", curr->name, curr->address);
    }

    fclose(extFile);
    free(extFilename);
    return 1;
}

int write_output_files(const char *baseFilename, SymbolNode *symTable,
                       CodeWord codeImage[], const int ic,
                       int dataImage[], const int dc,
                       ExternalRef *externalRefs) {
    int result = 1;

    if (!write_ob_file(baseFilename, codeImage, ic, dataImage, dc)) {
        result = 0;
    }
    if (!write_ent_file(baseFilename, symTable)) {
        result = 0;
    }
    if (!write_ext_file(baseFilename, externalRefs)) {
        result = 0;
    }

    return result;
}