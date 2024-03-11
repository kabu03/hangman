#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <conio.h>
#include <windows.h>

// This is the start menu, where the user decides if they want to start the game or quit.
void startMenu() {
	char chosenCharacter;
	do {
		system("cls");
		printf("Press S to start playing the game!\n");
		printf("Press Q to quit!\n");
		chosenCharacter = _getch();

		switch (chosenCharacter) {
		case 'S':
		case 's':
			system("cls");
			return;
		case 'Q':
		case 'q':
			printf("That's fine. I hope you try again later!\n");
			Sleep(2000);
			exit(0);
		default:
			printf("Please enter either S or Q, not any different letter!\n");
			Sleep(2000);
		}
	} while (chosenCharacter != 'S' && chosenCharacter != 's');
}
// This is the difficulty menu where the user can select a difficulty, and based on that difficulty, the user has a specific number of mistakes to make before the game terminates.
int difficultyMenu(int* difficulty) {
	char chosenCharacter1;
	do {
		system("cls");
		printf("Welcome to the Hangman game! Will you prevail, or lose?\n");
		printf("There is a total of four difficulties in this game, beginner, intermediate, hard, and EXTREME.\n");
		printf("Press B for beginner mode.\n");
		printf("Press I for intermediate mode.\n");
		printf("Press H for hard mode.\n");
		printf("Press E for extreme mode.\n\n");
		chosenCharacter1 = _getch();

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
			Sleep(2000);
			continue;
		}
		return *difficulty;
	} while (1);
}
// Function to convert a string to lowercase.
char* toLowercase(char* str) {
	if (str == NULL) return NULL;
	char* originalStr = str; // Saving the original pointer.
	while (*str) {
		*str = tolower((unsigned char)*str);
		str++;
	}
	return originalStr; // Returning the original pointer.
}
// Function of finding a random word in the external text file that has the same number of letters as requested by the user.
char* randomWord(int wordLength) {
	FILE* fptr = NULL;
	errno_t err;
	int maxLines = wordLength < 14 ? 3000 : 25; // Assuming 3000 lines in words.txt and 25 in longwords.txt, which is the case in my files.
	int randomLine = (rand() % maxLines) + 1;

	// Open the appropriate file
	err = wordLength < 14 ? fopen_s(&fptr, "words.txt", "r") : fopen_s(&fptr, "longwords.txt", "r");
	if (err != 0 || fptr == NULL) {
		return NULL;
	}

	char* word = (char*)malloc((wordLength + 2) * sizeof(char)); // +2 because we're taking into account the newline and null terminator
	if (word == NULL) {
		fclose(fptr);
		return NULL;
	}
	int found = 0;
	while (!found) {
		int currentLine = 0;
		int randomLine = (rand() % maxLines) + 1; // Get a new line number each time

		rewind(fptr); // Go back to the start of the file each time

		while (fgets(word, wordLength + 2, fptr)) {
			currentLine++;
			if (currentLine == randomLine) {
				if (strlen(word) == wordLength + 1 && word[wordLength] == '\n') {
					word[wordLength] = '\0'; // Terminate string properly
					found = 1;
					break;
				}
			}
		}

		if (!found) {
			// Could not find a valid word, try again
			continue;
		}
	}

	fclose(fptr);
	return word; // Return the word that we've found
}
void playHangman() {
	FILE* fptr;
	int wordLength;
	startMenu();
	int difficulty;
	int valid;
	difficultyMenu(&difficulty);
	// Scanning the number of letters of the word from the user.
	do {
		printf("Please enter the length of the word you would like to guess.\n");
		printf("Note that the length must be an integer between 2 and 15.\n");

		valid = scanf_s("%d", &wordLength);

		// Clearing the input buffer to handle non-integer inputs
		while (getchar() != '\n');

		if (valid == 1 && wordLength >= 2 && wordLength <= 15) {
			break; // Valid input, so break out of the loop.
		}
		else {
			printf("Error! Please enter a different, valid word length between 2 and 15.\n");
		}

	} while (1); // Will only break out on valid input.
	printf("The length of the word you'll have to guess is %d.\nGood luck!\n", wordLength);
	// Relation between difficulty level and number of mistakes the user is allowed to make.
	int mistakes = 0;
	if (difficulty == 1)
		mistakes = 10;
	else if (difficulty == 2)
		mistakes = 8;
	else if (difficulty == 3)
		mistakes = 6;
	else if (difficulty == 4)
		mistakes = 4;
	printf("You are permitted %d mistakes!\n", mistakes);
	//Creating the random word, and the underscore array which will be displayed to the user.
	char* randomw = randomWord(wordLength);
	if (randomw == NULL) {
		fprintf(stderr, "Failed to get a random word.\n");
		return; // Early return on error
	}
	randomw = toLowercase(randomw);
	char* underscores = (char*)malloc((wordLength+1) * sizeof(char));
	if (underscores == NULL) {
		fprintf(stderr, "Memory allocation failed\n");
		exit(EXIT_FAILURE);
	}
	for (int i = 0; i < wordLength; i++) {
		underscores[i] = '_';
		printf("%c ", underscores[i]);
	}
	underscores[wordLength] = '\0';
	// Variables that help in the main loop below, iterator is for the game to keep going, keeps incrementing by 1.
	int iterator = 1;
	int win;
	// The following wrongCharacters array will be used to store the user's wrong guesses.
	char wrongCharacters[11] = { 0 };
	int counter = 0;
	// Main loop that allows the user to play the game!
	for (int k = 0; k <= iterator; k++) {
		int letterRepeat = 0;
		win = 1;
		int guess = 0;
		printf("\nEnter a letter:\n");
		char gamechar;
		do {
			gamechar = _getch(); // Get one character input from the user.
			gamechar = tolower((unsigned char)gamechar); // Convert to lowercase.

			// If it's not an alphabetic character, keep prompting.
			if (!isalpha((unsigned char)gamechar)) {
				printf("Please enter a letter.\n");
			}

		} while (!isalpha((unsigned char)gamechar));
		// Scenario when the user enters a letter they have already entered previously.
		for (int i = 0; i < wordLength; i++) {
			if (gamechar == underscores[i] || gamechar == wrongCharacters[i]) {
				printf("You have already entered this letter previously!\n");
				letterRepeat = 1;
				break;
			}
			// If the guessed character was a correct one.
			if (randomw[i] == gamechar) {
				underscores[i] = gamechar;
				guess = 1;
				if (letterRepeat == 0)
					printf("Good job! %c is in the word, at position %d!\n", gamechar, (i + 1));
				continue;
			}
		}
		// Win is the variable that decides if the user won or not.
		for (int p = 0; p < wordLength; p++) {
			if (underscores[p] == '_')
				win = 0;
		}
		// Winning scenario!
		if (win == 1) {
			for (int i = 0; i < wordLength; i++) {
				printf("%c", underscores[i]);
			}
			printf("\nCongratulations, you've won the game!\n");
			printf("You still had %d mistake(s) left!\n", mistakes);
			printf("Thanks for playing! :)\n");
			Sleep(2000);
			return;
		}
		// If the guessed character was a wrong one.
		if (guess == 0 && letterRepeat == 0) {
			mistakes--;
			printf("Unfortunate! %c is not in the word.\n", gamechar);
			printf("You have %d mistake(s) left.\n", mistakes);
			wrongCharacters[counter] = gamechar;
			counter++;
			printf("Your wrong guesses (in order) are: ");
			for (int i = 0; i <= counter; i++) {
				if (wrongCharacters[i] != '\0')
					printf("%c,", wrongCharacters[i]);
			}
			printf("\n");
		}
		// Printing the word with underscores to represent missing letters, as well as the losing scenario!
		for (int i = 0; i < wordLength; i++) {
			if (mistakes == 0) {
				printf("You've lost the game! The word was %s\nBetter luck next time x_x\n", randomw);
				Sleep(2000);
				return;
			}
			printf("%c ", underscores[i]);
		}
		iterator++;
	}
	free(randomw);
	randomw = NULL;
	free(underscores);

}
// Main function!
int main(void) {
	// Seed to allow the program to give a random number.
	srand(time(0));
	char playAgain;

	do {
		playHangman(); // Play a round of Hangman.
		printf("Would you like to play again? Enter Y if so, and enter anything else if you'd like to quit. ");
		scanf_s(" %c", &playAgain, 1); // A space is added before %c to skip any leftover newline characters.

		while (getchar() != '\n'); // Clears the input buffer.

	} while (playAgain == 'Y' || playAgain == 'y');

	printf("I hope you return soon!\n");
	return 0;
}
