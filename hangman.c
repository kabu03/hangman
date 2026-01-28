#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <unistd.h> // Required for sleep() on Linux

// Clears the terminal screen (Linux/Unix specific)
void clearScreen() {
    system("clear");
}

// Cross-platform sleep (seconds)
void waitSeconds(int seconds) {
    sleep(seconds);
}

// Start menu: User decides to play or quit
void startMenu() {
    char chosenCharacter;
    do {
        clearScreen();
        printf("Press S to start playing the game!\n");
        printf("Press Q to quit!\n");
        
        // Using scanf with a space before %c to ignore whitespace/newlines
        scanf(" %c", &chosenCharacter);

        switch (chosenCharacter) {
        case 'S':
        case 's':
            clearScreen();
            return;
        case 'Q':
        case 'q':
            printf("That's fine. I hope you try again later!\n");
            waitSeconds(2);
            exit(0);
        default:
            printf("Please enter either S or Q, not any different letter!\n");
            waitSeconds(2);
        }
    } while (chosenCharacter != 'S' && chosenCharacter != 's');
}

// Difficulty menu
int difficultyMenu(int* difficulty) {
    char chosenCharacter1;
    do {
        clearScreen();
        printf("Welcome to the Hangman game! Will you prevail, or lose?\n");
        printf("There is a total of four difficulties in this game: beginner, intermediate, hard, and EXTREME.\n");
        printf("Press B for beginner mode.\n");
        printf("Press I for intermediate mode.\n");
        printf("Press H for hard mode.\n");
        printf("Press E for extreme mode.\n\n");
        
        scanf(" %c", &chosenCharacter1);

        switch (chosenCharacter1) {
        case 'B':
        case 'b':
            *difficulty = 1;
            break;
        case 'I':
        case 'i':
            *difficulty = 2;
            break;
        case 'H':
        case 'h':
            *difficulty = 3;
            break;
        case 'E':
        case 'e':
            *difficulty = 4;
            break;
        default:
            printf("Please enter a valid letter!\n");
            waitSeconds(2);
            continue;
        }
        return *difficulty;
    } while (1);
}

// Convert string to lowercase
char* toLowercase(char* str) {
    if (str == NULL) return NULL;
    char* originalStr = str;
    while (*str) {
        *str = tolower((unsigned char)*str);
        str++;
    }
    return originalStr;
}

// Find a random word in the external text file
char* randomWord(int wordLength) {
    FILE* fptr = NULL;
    int maxLines = wordLength < 14 ? 3000 : 25; 
    
    const char* filename = wordLength < 14 ? "words.txt" : "longwords.txt";
    fptr = fopen(filename, "r");

    if (fptr == NULL) {
        perror("Error opening file"); 
        return NULL;
    }

    // FIXED: Use a large static buffer to ensure we read the WHOLE line,
    // regardless of how long the word actually is.
    char lineBuffer[256]; 
    char* word = NULL;

    int found = 0;
    while (!found) {
        int currentLine = 0;
        int randomLine = (rand() % maxLines) + 1;

        rewind(fptr); 

        // Read into the large buffer
        while (fgets(lineBuffer, sizeof(lineBuffer), fptr)) {
            currentLine++;
            if (currentLine == randomLine) {
                // Calculate length of the read line
                size_t len = strlen(lineBuffer);
                
                // Remove the newline character if it exists
                if (len > 0 && lineBuffer[len - 1] == '\n') {
                    lineBuffer[len - 1] = '\0';
                    len--;
                }
                
                // Now check if this word is the length the user asked for
                if (len == (size_t)wordLength) {
                    // Allocate memory for the final word
                    word = (char*)malloc((wordLength + 1) * sizeof(char));
                    if (word == NULL) {
                        fclose(fptr);
                        return NULL;
                    }
                    // Copy from the safety buffer to the result
                    strcpy(word, lineBuffer);
                    found = 1;
                    break;
                }
            }
        }
    }

    fclose(fptr);
    return word;
}

void playHangman() {
    int wordLength;
    startMenu();
    int difficulty;
    int valid;
    difficultyMenu(&difficulty);

    // Scanning the number of letters
    do {
        printf("Please enter the length of the word you would like to guess (2-15):\n");
        
        // Standard scanf instead of scanf_s
        valid = scanf("%d", &wordLength);

        // Clear input buffer
        while (getchar() != '\n');

        if (valid == 1 && wordLength >= 2 && wordLength <= 15) {
            break; 
        } else {
            printf("Error! Please enter a valid length between 2 and 15.\n");
        }
    } while (1);

    printf("The length of the word you'll have to guess is %d.\nGood luck!\n", wordLength);

    int mistakes = 0;
    if (difficulty == 1) mistakes = 10;
    else if (difficulty == 2) mistakes = 8;
    else if (difficulty == 3) mistakes = 6;
    else if (difficulty == 4) mistakes = 4;

    printf("You are permitted %d mistakes!\n", mistakes);

    char* randomw = randomWord(wordLength);
    if (randomw == NULL) {
        fprintf(stderr, "Failed to get a random word. Ensure words.txt exists.\n");
        return;
    }
    randomw = toLowercase(randomw);
    
    char* underscores = (char*)malloc((wordLength + 1) * sizeof(char));
    if (underscores == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < wordLength; i++) {
        underscores[i] = '_';
        printf("%c ", underscores[i]);
    }
    underscores[wordLength] = '\0';

    int iterator = 1;
    int win;
    char wrongCharacters[12] = { 0 }; // Increased size slightly for safety
    int counter = 0;

    // Main game loop
    for (int k = 0; k <= iterator; k++) {
        int letterRepeat = 0;
        win = 1;
        int guess = 0;
        printf("\nEnter a letter:\n");
        char gamechar;
        
        // Input validation loop
        do {
            scanf(" %c", &gamechar); // Standard C input
            gamechar = tolower((unsigned char)gamechar);

            if (!isalpha((unsigned char)gamechar)) {
                printf("Please enter a letter.\n");
            }
        } while (!isalpha((unsigned char)gamechar));

        // Logic to check repeats
        for (int i = 0; i < wordLength; i++) {
            if (gamechar == underscores[i]) { // Check against correct guesses
                 printf("You have already found this letter!\n");
                 letterRepeat = 1;
                 break;
            }
        }
        // Check against wrong guesses
        for (int i = 0; i < counter; i++) {
             if (gamechar == wrongCharacters[i]) {
                 printf("You have already tried this letter!\n");
                 letterRepeat = 1;
                 break;
             }
        }

        if (letterRepeat) {
            // Don't penalize, just restart loop logic
            // Note: In original code, loop logic was loose, keeping it simple here.
        } else {
            // Check if correct
            for (int i = 0; i < wordLength; i++) {
                if (randomw[i] == gamechar) {
                    underscores[i] = gamechar;
                    guess = 1;
                }
            }
            
            if (guess) {
                 printf("Good job! %c is in the word!\n", gamechar);
            }
        }

        // Win Check
        win = 1;
        for (int p = 0; p < wordLength; p++) {
            if (underscores[p] == '_')
                win = 0;
        }

        if (win == 1) {
            for (int i = 0; i < wordLength; i++) {
                printf("%c", underscores[i]);
            }
            printf("\nCongratulations, you've won the game!\n");
            printf("You still had %d wrong guesses left!\n", mistakes);
            waitSeconds(2);
            free(randomw);
            free(underscores);
            return;
        }

        if (guess == 0 && letterRepeat == 0) {
            mistakes--;
            printf("Unfortunate! %c is not in the word.\n", gamechar);
            printf("You have %d mistake(s) left.\n", mistakes);
            wrongCharacters[counter] = gamechar;
            counter++;
            
            printf("Your wrong guesses: ");
            for (int i = 0; i < counter; i++) {
                printf("%c,", wrongCharacters[i]);
            }
            printf("\n");
        }

        // Lose Check
        if (mistakes == 0) {
             printf("You've lost! The word was: %s\n", randomw);
             waitSeconds(2);
             free(randomw);
             free(underscores);
             return;
        }

        // Print current state
        for (int i = 0; i < wordLength; i++) {
            printf("%c ", underscores[i]);
        }
		printf("\n--------------------------------------------------\n");
        iterator++;
    }
    
    // Safety cleanup (unreachable usually due to returns above)
    free(randomw);
    free(underscores);
}

int main(void) {
    srand(time(0));
    char playAgain;

    do {
        playHangman();
        printf("Would you like to play again? (Y/N): ");
        scanf(" %c", &playAgain);
        
        // Clear buffer
        while (getchar() != '\n'); 

    } while (playAgain == 'Y' || playAgain == 'y');

    printf("I hope you return soon!\n");
    return 0;
}