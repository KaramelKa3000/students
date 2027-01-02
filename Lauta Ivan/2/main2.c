#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int mode;
    int attempts = 0;

    printf("mode (1 or 2): ");
    scanf("%d", &mode);

    if (mode == 1) {
        srand(time(NULL));
        int secret = rand() % 1000 + 1;
        int guess;

        while (1) {
            printf("guess: ");
            scanf("%d", &guess);
            attempts++;

            if (guess < secret) {
                printf("greater\n");
            } else if (guess > secret) {
                printf("less\n");
            } else {
                printf("guessed\n");
                break;
            }
        }

        printf("attempts: %d\n", attempts);
    } else if (mode == 2) {
        int user_number;
        printf("your number: ");
        scanf("%d", &user_number);

        int low = 1;
        int high = 1000;
        int guess;

        while (1) {
            guess = (low + high) / 2;
            attempts++;
            printf("guess: %d\n", guess);

            char answer;
            scanf(" %c", &answer);

            if (answer == '>') {
                low = guess + 1;
            } else if (answer == '<') {
                high = guess - 1;
            } else if (answer == '=') {
                printf("guessed\n");
                break;
            }
        }

        printf("attempts: %d\n", attempts);
    } else {
        printf("bad mode\n");
    }

    return 0;
}