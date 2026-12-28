#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

static void flush_line(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { 
    }
}

int main(void) {
    srand((unsigned)time(NULL));

    char secret[6]; 
    char guess[100]; 

    int n;              
    int tries = 0;      
    int i, j;           

    do {
        printf("Enter length of number (2 to 5): ");
        if (scanf("%d", &n) != 1) {
            flush_line(); 
            continue;
        }
        flush_line();
    } while (n < 2 || n > 5); 

    int used[10] = {0}; 

    for (i = 0; i < n; i++) {
        int d;
        
        do {
            d = rand() % 10; 
        } while (used[d]); 

        used[d] = 1;                  
        secret[i] = (char)('0' + d);  
    }
    secret[n] = '\0'; 

    printf("I picked a %d-digit number with different digits.\n", n);
    printf("Bulls = right digit in right place.\n");
    printf("Cows  = right digit in wrong place.\n\n");



    while (1) {
        printf("Your guess: ");
        if (scanf("%99s", guess) != 1) break; 
        flush_line();

        if ((int)strlen(guess) != n) {
            printf("Invalid guess: must be exactly %d digits.\n\n", n);
            continue;
        }

        int ok = 1;
        for (i = 0; i < n; i++) {
            if (guess[i] < '0' || guess[i] > '9') {
                ok = 0;
                break;
            }
        }

        for (i = 0; ok && i < n; i++) {
            for (j = i + 1; j < n; j++) {
                if (guess[i] == guess[j]) {
                    ok = 0;
                    break;
                }
            }
            if (!ok) break;
        }

        if (!ok) {
            printf("Invalid guess: digits must be different.\n\n");
            continue; 
        }

        tries++; 

        int bulls = 0;
        int cows = 0;

        for (i = 0; i < n; i++) {
            if (guess[i] == secret[i]) {
                bulls++; 
            } else {
                for (j = 0; j < n; j++) {
                    if (guess[i] == secret[j]) {
                        cows++;
                        break; 
                    }
                }
            }
        }

        printf("Bulls: %d, Cows: %d\n\n", bulls, cows);

        
        if (bulls == n) {
            printf("You guessed it! Total attempts: %d\n", tries);
            break;
        }
    }

    return 0;
}