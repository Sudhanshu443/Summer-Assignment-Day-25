#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAMES 100     // Maximum number of names
#define MAX_LENGTH 100    // Maximum length of each name

// Function to remove trailing newline from fgets input
void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

int main() {
    char names[MAX_NAMES][MAX_LENGTH];
    int n;

    printf("Enter number of names (1-%d): ", MAX_NAMES);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_NAMES) {
        printf("Invalid number of names.\n");
        return 1;
    }

    // Clear input buffer after scanf
    while (getchar() != '\n');

    // Input names
    for (int i = 0; i < n; i++) {
        printf("Enter name %d: ", i + 1);
        if (fgets(names[i], sizeof(names[i]), stdin) == NULL) {
            printf("Error reading name.\n");
            return 1;
        }
        trim_newline(names[i]);
    }

    // Sorting using simple bubble sort
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(names[i], names[j]) > 0) {
                char temp[MAX_LENGTH];
                strcpy(temp, names[i]);
                strcpy(names[i], names[j]);
                strcpy(names[j], temp);
            }
        }
    }

    // Display sorted names
    printf("\nNames in alphabetical order:\n");
    for (int i = 0; i < n; i++) {
        printf("%s\n", names[i]);
    }

    return 0;
}