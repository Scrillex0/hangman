#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include "hangman.h"
#include <string.h>


int get_word(char secret[]){
    // check if file exists first and is readable
    FILE *fp = fopen(WORDLIST_FILENAME, "rb");
    if( fp == NULL ){
        fprintf(stderr, "No such file or directory: %s\n", WORDLIST_FILENAME);
        return 1;
    }

    // get the filesize first
    struct stat st;
    stat(WORDLIST_FILENAME, &st);
    long int size = st.st_size;

    do{
        // generate random number between 0 and filesize
        long int random = (rand() % size) + 1;
        // seek to the random position of file
        fseek(fp, random, SEEK_SET);
        // get next word in row ;)
        int result = fscanf(fp, "%*s %20s", secret);
        if( result != EOF )
            break;
    }while(1);

    fclose(fp);

    return 0;
}


// task 1

int is_word_guessed(const char secret[], const char letters_guessed[]){
    int secret_len = strlen(secret);
    int lettersGuessedLen = strlen(letters_guessed);
    int foundLetterFlag = 0;
    for(int i = 0; i < secret_len; i++){
        foundLetterFlag = 0;
        for(int j = 0; j < lettersGuessedLen; j++){
            if(secret[i] == letters_guessed[j]){
                foundLetterFlag = 1;
                break;
            }
        }
        if(foundLetterFlag == 0)
            return 0;
    }
    return 1;
}

// task 2
void get_guessed_word(const char secret[], const char letters_guessed[], char guessed_word[]){
    int secretLen = strlen(secret);
    int lgLen = strlen(letters_guessed);

    for (int i = 0; i < secretLen; i++) {
        int findFlag = 0;
        for (int j = 0; j < lgLen; j++) {
            if (secret[i] == letters_guessed[j]) {
                findFlag = 1;
                break;
            }
        }

        if (findFlag) {
            guessed_word[i] = secret[i];
        } else {
            guessed_word[i] = '_';
        }
    }

    guessed_word[secretLen] = '\0';
}



// task 3

void get_available_letters(const char letters_guessed[], char available_letters[]) {
    int lgLen = strlen(letters_guessed);
    // 97 - 122
    int symbol = 97; // a
    int alIndex = 0;
    while (symbol <= 122) {
        int findFlag = 0;
        for (int i = 0; i < lgLen; i++) {
            if (letters_guessed[i] == symbol) {
                findFlag = 1;
                break;
            }
        }
        if (!findFlag) {
            available_letters[alIndex] = symbol;
            alIndex++;
        }
        symbol++;
    }
    available_letters[alIndex] = '\0';
}


// task 4

void hangman(const char secret[]) {
    int secretLen = strlen(secret);
    int attempts = 8;
    char available_letters[255] = "";
    char letters_guessed[255] = "";
    char guessed_word[255] = "";
    char input[20];

    printf("Welcome to the game, Hangman!\n");
    printf("I am thinking of a word that is %d letters long.\n", secretLen);

    while (attempts > 0) {

        printf("-------------\n");
        printf("You have %d guesses left.\n", attempts);

        get_available_letters(letters_guessed, available_letters);

        printf("Available letters: %s\n", available_letters);

        printf("Please guess a letter: ");
        fgets(input, 20, stdin);

        if (input[1] == '\n') {
            char letter = input[0];

            if (letter >= 65 &&
                letter <= 90) {
                letter = letter + 32;
            }


            if (!(letter >= 97 && letter <= 122)) {

                get_guessed_word(secret, letters_guessed, guessed_word);

                printf("Oops! '%c' is not a valid letter: ", letter);

                for (int i = 0; guessed_word[i] != '\0'; i++) {
                    printf("%c ", guessed_word[i]);
                }

                printf("\n");
                continue;
            }


            int alreadyUsedFlag = 0;

            for (int i = 0; letters_guessed[i] != '\0'; i++) {
                if (letters_guessed[i] == letter) {
                    alreadyUsedFlag = 1;
                    break;
                }
            }

            if (alreadyUsedFlag) {
                get_guessed_word(secret, letters_guessed, guessed_word);
                printf("Oops! You've already guessed that letter: ");
                for (int i = 0; guessed_word[i] != '\0'; i++) {
                    printf("%c ", guessed_word[i]);
                }

                printf("\n");

                continue;
            }

            int lgLen = strlen(letters_guessed);
            letters_guessed[lgLen] = letter;
            letters_guessed[lgLen + 1] = '\0';


            int foundFlag = 0;

            for (int i = 0; i < secretLen; i++) {
                if (secret[i] == letter) {
                    foundFlag = 1;
                    break;
                }
            }

            get_guessed_word(secret, letters_guessed, guessed_word);

            if (foundFlag) {
                printf("Good guess: ");
            } else {
                attempts--;
                printf("Oops! That letter is not in my word: ");
            }

            for (int i = 0; guessed_word[i] != '\0'; i++) {
                printf("%c ", guessed_word[i]);
            }

            printf("\n");

            if (is_word_guessed(secret, letters_guessed)) {
                printf("-------------\n");
                printf("Congratulations, you won!\n");
                return;
            }

        } else {

            for (int i = 0;input[i] != '\0'; i++) {
                if (input[i] == '\n') {
                    input[i] = '\0';
                    break;
                }
            }

            for (int i = 0; input[i] != '\0'; i++) {
                if (input[i] >= 65 && input[i] <= 90) {
                    input[i] = input[i] + 32;
                }
            }

            int sameFlag = 1;
            for (int i = 0; input[i] != '\0' || secret[i] != '\0'; i++) {
                if (input[i] != secret[i]) {
                    sameFlag = 0;
                    break;
                }
            }

            if (sameFlag) {
                printf("Congratulations, you won!\n");
            } else {
                printf("Sorry, bad guess. The word was %s.\n", secret);
            }
            return;
        }
    }


    printf("-------------\n");
    printf("Sorry, you ran out of guesses. The word was %s.\n", secret);
}
