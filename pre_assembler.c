#include <stdio.h>
#include "pre_assembler.h"
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LEN 82

int IsEmptyOrComment(char *line) {
    char *p = line;

    while (*p && isspace(*p)) p++;

    if (*p == '\0' || *p == ';') return (1);

    return (0);
}