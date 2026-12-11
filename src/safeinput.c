#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "safeinput.h"

void rensa_rad(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* tom resten av raden */
    }
}

int las_rad(char *buffert, size_t storlek) {
    if (buffert == NULL || storlek < 2) {
        return 0;
    }

    if (fgets(buffert, (int)storlek, stdin) == NULL) {
        buffert[0] = '\0';
        return feof(stdin) ? -1 : 0;
    }

    size_t langd = strlen(buffert);
    if (langd > 0 && buffert[langd - 1] == '\n') {
        buffert[langd - 1] = '\0';
        return 1;
    }

    rensa_rad();
    buffert[0] = '\0';
    return feof(stdin) ? -1 : 0;
}

int las_heltal(int *varde) {
    char rad[64];
    char *slut = NULL;
    long tal;
    int status;

    if (varde == NULL) {
        return 0;
    }

    status = las_rad(rad, sizeof(rad));
    if (status == -1) {
        return -1;
    }
    if (status == 0 || rad[0] == '\0') {
        return 0;
    }

    errno = 0;
    tal = strtol(rad, &slut, 10);
    if (errno == ERANGE || slut == rad || *slut != '\0') {
        return 0;
    }
    if (tal < INT_MIN || tal > INT_MAX) {
        return 0;
    }

    *varde = (int)tal;
    return 1;
}