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
/* write the .ent file - one line per entry symbol, sorted by address. */
/* file is skipped if no entries exist. */
static int write_ent_file(const char *baseFilename, SymbolNode *symTable) {
    char *entFilename;
    FILE *entFile;
    SymbolNode *curr;
    SymbolNode *entries[MEMORY_SIZE];
    SymbolNode *temp;
    int count = 0;
    int i, j;

    /* collect all entry symbols */
    for (curr = symTable; curr != NULL; curr = curr->next) {
        if (curr->type == SYM_ENTRY) {
            entries[count] = curr;
            count++;
        }
    }

    if (count == 0) {
        return 1;
    }

    /* sort entries by address (insertion sort) */
    for (i = 1; i < count; i++) {
        temp = entries[i];
        j = i - 1;
        while (j >= 0 && entries[j]->value > temp->value) {
            entries[j + 1] = entries[j];
            j--;
        }
        entries[j + 1] = temp;
    }

    /* build the filename */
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

    /* write the entries in sorted order */
    for (i = 0; i < count; i++) {
        fprintf(entFile, "%s %04d\n", entries[i]->name, entries[i]->value);
    }

    fclose(entFile);
    free(entFilename);
    return 1;
}

/* write the .ext file - one line per external use, sorted by address. */
/* file is skipped if the list is empty. */
static int write_ext_file(const char *baseFilename, ExternalRef *externalRefs) {
    char *extFilename;
    FILE *extFile;
    ExternalRef *curr;
    ExternalRef *refs[MEMORY_SIZE];
    ExternalRef *temp;
    int count = 0;
    int i, j;

    if (externalRefs == NULL) {
        return 1;
    }

    /* collect all external refs */
    for (curr = externalRefs; curr != NULL; curr = curr->next) {
        refs[count] = curr;
        count++;
    }

    /* sort refs by address (insertion sort) */
    for (i = 1; i < count; i++) {
        temp = refs[i];
        j = i - 1;
        while (j >= 0 && refs[j]->address > temp->address) {
            refs[j + 1] = refs[j];
            j--;
        }
        refs[j + 1] = temp;
    }

    /* build the filename */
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

    /* write the refs in sorted order */
    for (i = 0; i < count; i++) {
        fprintf(extFile, "%s %04d\n", refs[i]->name, refs[i]->address);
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