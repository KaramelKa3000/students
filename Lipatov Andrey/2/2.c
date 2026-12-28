#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static void flush_line(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        
    }
}

/* Режим 1*/
static void play_mode1(void) {
    int secret = rand() % 1000 + 1;
    int guess = 0;
    int tries = 0;

    printf("A number between 1 and 1000 has been chosen.\n");
    
    while (1) {
        printf("Enter your guess: ");
        if (scanf("%d", &guess) != 1) {
            flush_line();
            printf("Please enter an integer.\n");
            continue;
        }
        tries++;

        if (guess < secret) {
            printf("The secret number is greater.\n");
        } else if (guess > secret) {
            printf("The secret number is smaller.\n");
        } else {
            printf("You guessed it!\n");
            break;
        }
    }
    printf("Total attempts: %d\n", tries);
}

/* Режим 2 */
static void play_mode2(void) {
    int num = 0;
    printf("Think of a number between 1 and 1000 and enter it here: ");
    
    if (scanf("%d", &num) != 1) {
        flush_line();
        return;
    }
    flush_line();

    if (num < 1 || num > 1000) {
        printf("The number must be between 1 and 1000.\n");
        return;
    }

    int lo = 1, hi = 1000, tries = 0;
    char ans;

    printf("Now I will try to guess. Answer with '>', '<', or '='\n");

    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        tries++;
        printf("My guess: %d (enter >, <, or =): ", mid);
        
        if (scanf(" %c", &ans) != 1) {
            break;
        }
        flush_line();

        if (ans == '=') {
            printf("I guessed it!\n");
            break;
        } else if (ans == '>') {
            lo = mid + 1;   
        } else if (ans == '<') {
            hi = mid - 1;   
        } else {
            printf("Invalid answer. Use only '>', '<', or '='.\n");
            tries--;        
        }
    }

    printf("Total attempts: %d\n", tries);
}

int main(void) {
    srand((unsigned)time(NULL));

    int mode = 0;
    printf("Choose mode (1 - you guess, 2 - I guess): ");
    
    if (scanf("%d", &mode) != 1) {
        flush_line();
        return 1;
    }

    if (mode == 1) {
        play_mode1();
    } else if (mode == 2) {
        play_mode2();
    } else {
        printf("Invalid mode. Choose 1 or 2.\n");
    }

    return 0;
}