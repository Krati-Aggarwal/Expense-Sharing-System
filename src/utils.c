#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../include/utils.h"

int IsSame(const char a[], const char b[]) {
    return strcmp(a, b) == 0;
}

void CopyString(char dest[], const char src[]) {
    /* caller must ensure dest is large enough; used only with our own
     * fixed-size (MAX_NAME_LEN / MAX_REFID_LEN) buffers */
    strcpy(dest, src);
}

/* Reads one line safely (no overflow, unlike scanf("%s", buf)) and strips
 * the trailing newline. If the typed line is longer than the buffer, the
 * remainder is discarded from stdin instead of corrupting memory. */
int ReadLine(char *dest, int size) {
    if (fgets(dest, size, stdin) != NULL) {
        int len = (int)strlen(dest);
        if (len > 0 && dest[len - 1] == '\n') {
            dest[len - 1] = '\0';
        } else {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) { /* discard overflow */ }
        }
        return 1;
    }
    dest[0] = '\0';
    return 0; /* EOF or stream error */
}

int ReadIntInRange(const char *prompt, int min, int max) {
    char buf[64];
    int value;
    while (1) {
        printf("%s", prompt);
        if (!ReadLine(buf, sizeof(buf))) { printf("\nInput closed. Exiting.\n"); exit(0); }
        if (sscanf(buf, "%d", &value) == 1 && value >= min && value <= max) {
            return value;
        }
        printf("Invalid input. Please enter a whole number between %d and %d.\n", min, max);
    }
}

float ReadPositiveFloat(const char *prompt) {
    char buf[64];
    float value;
    while (1) {
        printf("%s", prompt);
        if (!ReadLine(buf, sizeof(buf))) { printf("\nInput closed. Exiting.\n"); exit(0); }
        if (sscanf(buf, "%f", &value) == 1 && value > 0) {
            return value;
        }
        printf("Invalid input. Please enter a positive number.\n");
    }
}

float ReadNonNegativeFloat(const char *prompt) {
    char buf[64];
    float value;
    while (1) {
        printf("%s", prompt);
        if (!ReadLine(buf, sizeof(buf))) { printf("\nInput closed. Exiting.\n"); exit(0); }
        if (sscanf(buf, "%f", &value) == 1 && value >= 0) {
            return value;
        }
        printf("Invalid input. Please enter a number that is 0 or more.\n");
    }
}

void ReadName(char *dest, int size, const char *prompt) {
    while (1) {
        printf("%s", prompt);
        if (!ReadLine(dest, size)) { printf("\nInput closed. Exiting.\n"); exit(0); }
        int len = (int)strlen(dest);
        int ok = (len > 0);
        for (int i = 0; i < len; i++) {
            if (!isalpha((unsigned char)dest[i])) { ok = 0; break; }
        }
        if (ok) return;
        printf("Invalid name. Please use alphabets only (no spaces/numbers), and don't leave it blank.\n");
    }
}

void ReadToken(char *dest, int size, const char *prompt) {
    while (1) {
        printf("%s", prompt);
        if (!ReadLine(dest, size)) { printf("\nInput closed. Exiting.\n"); exit(0); }
        int len = (int)strlen(dest);
        int ok = (len > 0);
        for (int i = 0; i < len; i++) {
            if (!isalnum((unsigned char)dest[i])) { ok = 0; break; }
        }
        if (ok) return;
        printf("Invalid input. Use letters/numbers only, no spaces, and don't leave it blank.\n");
    }
}
