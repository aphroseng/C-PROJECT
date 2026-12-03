
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void analyze(char *currentCharacter, int *vowels,
             int *consonants, int *digits,
             int *specialCharacters) {

    *vowels = 0;
    *consonants = 0;
    *digits = 0;
    *specialCharacters = 0;

    while(*currentCharacter != '\0') {

        if(*currentCharacter == 'a' || *currentCharacter == 'e' ||
           *currentCharacter == 'i' || *currentCharacter == 'o' ||
           *currentCharacter == 'u' || *currentCharacter == 'A' ||
           *currentCharacter == 'E' || *currentCharacter == 'I' ||
           *currentCharacter == 'O' || *currentCharacter == 'U') {

            (*vowels)++;
        }

        else if((*currentCharacter >= 'a' && *currentCharacter <= 'z') ||
                (*currentCharacter >= 'A' && *currentCharacter <= 'Z')) {

            (*consonants)++;
        }

        else if(*currentCharacter >= 0 && *currentCharacter <= 9) {

            (*digits)++;
        }

        else if(*currentCharacter != ' ' &&
                *currentCharacter != '\n' &&
                *currentCharacter != '\t') {

            (*specialCharacters)++;
        }

        currentCharacter++;
    }
}

void reverse(char *firstCharacter) {

    char *lastCharacter = firstCharacter;
    char temporaryCharacter;

    while(*lastCharacter != '\0') {
        lastCharacter++;
    }

    if(lastCharacter == firstCharacter) {
        return;
    }

    lastCharacter--;

    while(firstCharacter < lastCharacter) {

        temporaryCharacter = *firstCharacter;
        *firstCharacter = *lastCharacter;
        *lastCharacter = temporaryCharacter;

        firstCharacter++;
        lastCharacter--;
    }
}

int isPalindrome(char *firstCharacter) {

    char *lastCharacter = firstCharacter;

    while(*lastCharacter != '\0') {
        lastCharacter++;
    }

    if(lastCharacter == firstCharacter) {
        return 1;
    }

    lastCharacter--;

    while(firstCharacter < lastCharacter) {

        if(*firstCharacter == ' ') {
            firstCharacter++;
        }

        else if(*lastCharacter == ' ') {
            lastCharacter--;
        }

        else if(tolower((unsigned char)*firstCharacter) !=
                tolower((unsigned char)*lastCharacter)) {

            return 0;
        }

        else {
            firstCharacter++;
            lastCharacter--;
        }
    }

    return 1;
}

int main() {

    char sentence[100];
    char originalSentence[100];

    int vowels, consonants, digits, specialCharacters;

    printf("Enter a sentence: ");
    fgets(sentence, sizeof(sentence), stdin);

    sentence[strcspn(sentence, "\n")] = '\0';

    strcpy(originalSentence, sentence);

    analyze(sentence, &vowels, &consonants,
            &digits, &specialCharacters);

    printf("\nNumber of vowels: %d", vowels);
    printf("\nNumber of consonants: %d", consonants);
    printf("\nNumber of digits: %d", digits);
    printf("\nNumber of special characters: %d", specialCharacters);

    printf("\nOriginal sentence: %s", originalSentence);

    reverse(sentence);

    printf("\nReversed sentence: %s", sentence);

    if(isPalindrome(originalSentence)) {
        printf("\nThe sentence is a palindrome.");
    }
    else {
        printf("\nThe sentence is not a palindrome.");
    }

    return 0;
}
