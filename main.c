#include <stdio.h>
#include "hangman.h"
#include <stdlib.h>
#include <time.h>

int main(){
    srand(time(NULL));

    char secret[255] = "";
    get_word(secret);
    hangman(secret);


    // char letters_guessed[255] = "acbt";
    // char available_letters[255] = "";

    // char input[255] = "";
    // fgets(input, 255, stdin);

    // // if (get_word(secret)) {
    // //    printf("Error\n");
    // //    return 1;
    // //}

    // printf("%s\n", secret);

    // int result = is_word_guessed(secret, letters_guessed);

    // if(result){
    //     printf("success\n");
    // } else {
    //     printf("not success\n");
    // }

    
    // get_available_letters(letters_guessed, available_letters);

    // printf("%s\n", available_letters);

    return 0;
}