#include "text_manipulation.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int calculate_length(char *text) {
    int index = 0;
    while (text[index] != '\0') {
        index++;
    }
    return index;
}

void duplicate_text(char *destination, char *source) {
    int index = 0;
    while (source[index] != '\0') {
        destination[index] = source[index];
        index++;
    }
    destination[calculate_length(source)] = '\0';
}

void append_text(char *original, char *additional) {
    int original_length = calculate_length(original);
    duplicate_text(original + original_length, additional);
}

char* form_path(char *base, char *entry) {
    int base_length = calculate_length(base);
    int entry_length = calculate_length(entry);

    char *path = malloc(base_length + entry_length + 2); // +2 for '/' and '\0'

    if (path == NULL) {
        printf("Error: Failed to allocate memory for path.\n");
        return NULL;
    }

    duplicate_text(path, base);
    append_text(path, "/");
    append_text(path, entry);

    return path;
}
