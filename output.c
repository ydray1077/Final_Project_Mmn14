#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "output.h"
#include "first_pass.h"

/* write the .ob file - header (code count, data count) and one line per word. */
/* value is masked with 0xFFF so negatives print as 12 bit two's complement. */
static int write_ob_file(const char *baseFilename, CodeWord codeImage[], const int ic,
                         int dataImage[], const int dc) {
    char *obFilename;                           /* the .ob file name (baseFilename + ".ob"). */
    FILE *obFile;                               /* output file handle. */
    int addr;                                   /* iterator over code and data sections. */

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

/* write the .ent file - one line per entry symbol, sorted by address. */
/* file is skipped if no entries exist. */
static int write_ent_file(const char *baseFilename, SymbolNode *symTable) {
    char *entFilename;                          /* the .ent file name (baseFilename + ".ent"). */
    FILE *entFile;                              /* output file handle. */
    SymbolNode *curr;                           /* iterator over the symbol table. */
    SymbolNode *entries[MEMORY_SIZE];           /* temp array of pointers to SYM_ENTRY nodes for sorting. */
    SymbolNode *temp;                           /* held value during insertion sort. */
    int count = 0;                              /* number of entry symbols collected so far. */
    int insertPos;                              /* outer index - the entry we are placing into its sorted spot. */
    int comparePos;                             /* inner index - walks back to find the right slot for insertPos. */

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
    for (insertPos = 1; insertPos < count; insertPos++) {
        temp = entries[insertPos];
        comparePos = insertPos - 1;
        while (comparePos >= 0 && entries[comparePos]->value > temp->value) {
            entries[comparePos + 1] = entries[comparePos];
            comparePos--;
        }
        entries[comparePos + 1] = temp;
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
    for (insertPos = 0; insertPos < count; insertPos++) {
        fprintf(entFile, "%s %04d\n", entries[insertPos]->name, entries[insertPos]->value);
    }

    fclose(entFile);
    free(entFilename);
    return 1;
}

/* write the .ext file - one line per external use, sorted by address. */
/* file is skipped if the list is empty. */
static int write_ext_file(const char *baseFilename, ExternalRef *externalRefs) {
    char *extFilename;                          /* the .ext file name (baseFilename + ".ext"). */
    FILE *extFile;                              /* output file handle. */
    ExternalRef *curr;                          /* iterator over the externalRefs list. */
    ExternalRef *refs[MEMORY_SIZE];             /* temp array of pointers to external refs for sorting. */
    ExternalRef *temp;                          /* held value during insertion sort. */
    int count = 0;                              /* number of external refs collected so far. */
    int insertPos;                              /* outer index - the ref we are placing into its sorted spot. */
    int comparePos;                             /* inner index - walks back to find the right slot for insertPos. */

    if (externalRefs == NULL) {
        return 1;
    }

    /* collect all external refs */
    for (curr = externalRefs; curr != NULL; curr = curr->next) {
        refs[count] = curr;
        count++;
    }

    /* sort refs by address (insertion sort) */
    for (insertPos = 1; insertPos < count; insertPos++) {
        temp = refs[insertPos];
        comparePos = insertPos - 1;
        while (comparePos >= 0 && refs[comparePos]->address > temp->address) {
            refs[comparePos + 1] = refs[comparePos];
            comparePos--;
        }
        refs[comparePos + 1] = temp;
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
    for (insertPos = 0; insertPos < count; insertPos++) {
        fprintf(extFile, "%s %04d\n", refs[insertPos]->name, refs[insertPos]->address);
    }

    fclose(extFile);
    free(extFilename);
    return 1;
}

int write_output_files(const char *baseFilename, SymbolNode *symTable,
                       CodeWord codeImage[], const int ic,
                       int dataImage[], const int dc,
                       ExternalRef *externalRefs) {
    int result = 1;                             /* 0 if any write failed, 1 if all succeeded. */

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