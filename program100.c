#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_LEN   50

// Function to swap two strings
void swap(char a[], char b[]) {
    char temp[MAX_LEN];
    strcpy(temp, a);
    strcpy(a, b);
    strcpy(b, temp);
}

// Stable sort words by length (Bubble Sort)
void sortByLength(char words[][MAX_LEN], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (strlen(words[j]) > strlen(words[j + 1])) {
                swap(words[j], words[j + 1]);
            }
        }
    }
}

int main() {
    char input[1000];
    char words[MAX_WORDS][MAX_LEN];
    int count = 0;

    printf("Enter a sentence: ");
    if (!fgets(input, sizeof(input), stdin)) {
        printf("Error reading input.\n");
        return 1;
    }

    // Tokenize input into words
    char *token = strtok(input, " \t\n");
    while (token != NULL) {
        if (count >= MAX_WORDS) {
            printf("Too many words! Max allowed is %d.\n", MAX_WORDS);
            return 1;
        }
        strncpy(words[count], token, MAX_LEN - 1);
        words[count][MAX_LEN - 1] = '\0'; // Ensure null termination
        count++;
        token = strtok(NULL, " \t\n");
    }

    if (count == 0) {
        printf("No words entered.\n");
        return 0;
    }

    // Sort words by length
    sortByLength(words, count);

    // Output sorted words
    printf("\nWords sorted by length:\n");
    for (int i = 0; i < count; i++) {
        printf("%s\n", words[i]);
    }

    return 0;
}
