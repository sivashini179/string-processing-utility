#include <stdio.h>
#include <string.h>

#define MAX_LEN 256

char to_lower_char(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c + ('a' - 'A');
    }
    return c;
}

void reverse_string(char s[]) {
    int len = strlen(s);
    int i = 0, j = len - 1;
    while (i < j) {
        char temp = s[i];
        s[i] = s[j];
        s[j] = temp;
        i++;
        j--;
    }
}

int is_palindrome(char s[]) {
    int len = strlen(s);
    if (len == 0) return 0;

    int i = 0, j = len - 1;
    while (i < j) {
        if (to_lower_char(s[i]) != to_lower_char(s[j])) {
            return 0;
        }
        i++;
        j--;
    }
    return 1;
}

int count_vowels(char s[]) {
    int count = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        char c = to_lower_char(s[i]);
        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
            count++;
        }
    }
    return count;
}

void save_log(char line[]) {
    FILE *fp = fopen("string_log.txt", "a");
    if (fp == NULL) {
        printf("Could not open log file.\n");
        return;
    }
    fprintf(fp, "%s\n", line);
    fclose(fp);
}

int main() {
    int choice;
    char text[MAX_LEN];
    char copy[MAX_LEN];

    do {
        printf("\n1. Reverse String\n");
        printf("2. Check Palindrome\n");
        printf("3. Count Vowels\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar(); /* clear newline */

        if (choice >= 1 && choice <= 3) {
            printf("Enter string: ");
            fgets(text, MAX_LEN, stdin);
            text[strcspn(text, "\n")] = '\0';
        }

        if (choice == 1) {
            strcpy(copy, text);
            reverse_string(copy);
            printf("Reversed: %s\n", copy);
            save_log(copy);
        } else if (choice == 2) {
            if (is_palindrome(text)) {
                printf("Palindrome: Yes\n");
                save_log("Palindrome: Yes");
            } else {
                printf("Palindrome: No\n");
                save_log("Palindrome: No");
            }
        } else if (choice == 3) {
            int v = count_vowels(text);
            printf("Vowel count: %d\n", v);
            save_log(text);
        } else if (choice != 4) {
            printf("Invalid choice.\n");
        }
    } while (choice != 4);

    return 0;
}
