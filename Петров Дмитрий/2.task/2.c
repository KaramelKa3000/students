#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN_NUM 1
#define MAX_NUM 1000

/* Random choice of number*/
void modeUserGuesses(void)
{
    int secret = MIN_NUM + rand() % (MAX_NUM - MIN_NUM + 1);
    int guess;
    int attempts = 0;

    printf("\n Mode 1: You guess the number \n");
    printf("I have picked a number between %d and %d.\n", MIN_NUM, MAX_NUM);

    for (;;) {
        printf("Your guess: ");
        if (scanf("%d", &guess) != 1) {
            printf("Invalid input. Please enter a number.\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF) { }
            continue;
        }
        attempts++;

        if (guess < MIN_NUM || guess > MAX_NUM) {
            printf("Please enter a number in range %d..%d.\n", MIN_NUM, MAX_NUM);
            attempts--;               /* don't count invalid guesses */
            continue;
        }

        if (guess < secret) {
            printf("The number is greater.\n");
        } else if (guess > secret) {
            printf("The number is less.\n");
        } else {
            printf("You guessed it! The number was %d.\n", secret);
            printf("Number of attempts: %d\n", attempts);
            break;
        }
    }
}

/*Mode 2*/
void modeComputerGuesses(void)
{
    int secret;
    int low = MIN_NUM, high = MAX_NUM;
    int guess;
    int attempts = 0;
    char response;

    printf("\n=== Mode 2: I guess the number ===\n");
    printf("Please enter the number you have in mind (%d..%d): ", MIN_NUM, MAX_NUM);

    if (scanf("%d", &secret) != 1 || secret < MIN_NUM || secret > MAX_NUM) {
        printf("Invalid number. Returning to menu.\n");
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
        return;
    }

    for (;;) {
        guess = low + (high - low) / 2;
        attempts++;
        printf("Attempt %d: Is your number %d? (> / < / =): ", attempts, guess);
        if (scanf(" %c", &response) != 1) {
            printf("Invalid input.\n");
            return;
        }
        if (response == '=') {
            printf("I guessed it! The number was %d.\n", guess);
            printf("Number of attempts: %d\n", attempts);
            break;
        } else if (response == '>') {
            low = guess + 1;
        } else if (response == '<') {
            high = guess - 1;
        } else {
            printf("Please answer with >, < or =.\n");
            attempts--;
            continue;
        }

        if (low > high) {
            printf("Inconsistent answers — no number matches your responses.\n");
            break;
        }
    }
}

int main(void)
{
    int choice;

    srand((unsigned)time(NULL));
    printf("Choose a mode:\n");
    printf("1 - Computer pick a number, you guess\n");
    printf("2 - You pick a number, computer guess\n");
    printf("Your choice: ");

    if (scanf("%d", &choice) != 1) {
        printf("Invalid input.\n");
        return 1;
    }

    if (choice == 1) {
        modeUserGuesses();
    } else if (choice == 2) {
        modeComputerGuesses();
    } else {
        printf("Invalid mode. Please choose 1 or 2.\n");
        return 1;
    }

    return 0;
}