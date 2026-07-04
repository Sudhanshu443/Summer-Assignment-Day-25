#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_STRINGS 50
#define MAX_LEN 100

// Function to find common characters in all strings
void findCommonChars(char strings[][MAX_LEN], int n) {
    int freq[26] = {0}; // Frequency array for lowercase letters
    int temp[26];
    int i, j;

    // Initialize frequency with first string's characters
    for (i = 0; strings[0][i] != '\0'; i++) {
        if (isalpha(strings[0][i])) {
            freq[tolower(strings[0][i]) - 'a'] = 1;
        }
    }

    // Compare with remaining strings
    for (i = 1; i < n; i++) {
        memset(temp, 0, sizeof(temp)); // Reset temp array
        for (j = 0; strings[i][j] != '\0'; j++) {
            if (isalpha(strings[i][j])) {
                temp[tolower(strings[i][j]) - 'a'] = 1;
            }
        }
        // Update freq to keep only common characters
        for (j = 0; j < 26; j++) {
            freq[j] = freq[j] && temp[j];
        }
    }

    // Display common characters
    printf("Common characters: ");
    int found = 0;
    for (i = 0; i < 26; i++) {
        if (freq[i]) {
            printf("%c ", i + 'a');
            found = 1;
        }
    }
    if (!found) {
        printf("None");
    }
    printf("\n");
}

int main() {
    int n, i;
    char strings[MAX_STRINGS][MAX_LEN];

    printf("Enter number of strings: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX_STRINGS) {
        printf("Invalid number of strings.\n");
        return 1;
    }

    getchar(); // Clear newline from buffer

    for (i = 0; i < n; i++) {
        printf("Enter string %d: ", i + 1);
        if (!fgets(strings[i], sizeof(strings[i]), stdin)) {
            printf("Error reading string.\n");
            return 1;
        }
        strings[i][strcspn(strings[i], "\n")] = '\0'; // Remove newline
        if (strlen(strings[i]) == 0) {
            printf("Empty string entered. Exiting.\n");
            return 1;
        }
    }

    findCommonChars(strings, n);

    return 0;
}
