



#include "hangman_helpers.h"

bool is_lowercase_letter(char c) {
    return c >= 'a' && c <= 'z';
}

bool validate_secret(const char *secret) {
    size_t length = strlen(secret);
    for (size_t i = 0; i < length; i++) {
        
        if (!is_lowercase_letter(secret[i]) && !string_contains_character(punctuation, secret[i])) {
            printf("invalid character: '%c'\n", secret[i]);
            printf("the secret phrase must contain only lowercase letters, spaces, hyphens, and "
                   "apostrophes\n");
            return false;
        }
    }
    if (length > 256) {
        printf("the secret phrase is over 256 characters\n");
        return false;
    }

    return true;
}

bool string_contains_character(const char *s, char c) {
    while (*s != '\0') { 
        if (*s == c) { 
            return true; 
        }
        s++;
    }
    return false; 
}

char read_letter(void) {
    char letter;
    printf("Guess a letter: ");
    scanf("%c", &letter);

    
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
    return letter;
}





















