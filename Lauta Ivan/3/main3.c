#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int has_repeats(int number, int digits) {
    int seen[10] = {0};
    int i;
    for (i = 0; i < digits; i++) {
        int digit = number % 10;
        if (seen[digit]) return 1;
        seen[digit] = 1;
        number /= 10;
    }
    return 0;
}

int main() {
    int length;
    int attempts = 0;

    printf("length (2-5): ");
    scanf("%d", &length);

    if (length < 2 || length > 5) {
        printf("bad length\n");
        return 0;
    }

    srand(time(NULL));
    int secret;
    do {
        secret = 0;
        int used[10] = {0};
        int i;
        for (i = 0; i < length; i++) {
            int digit;
            do {
                digit = rand() % 10;
            } while (used[digit]);
            used[digit] = 1;
            secret = secret * 10 + digit;
        }
    } while (secret < 1);

    int guess;
    while (1) {
        printf("guess: ");
        scanf("%d", &guess);
        attempts++;

        if (has_repeats(guess, length)) {
            printf("repeats not allowed\n");
            continue;
        }

        int bulls = 0;
        int cows = 0;
        int secret_copy = secret;
        int guess_copy = guess;
        int secret_digits[5];
        int guess_digits[5];
        int i, j;

        for (i = length - 1; i >= 0; i--) {
            secret_digits[i] = secret_copy % 10;
            secret_copy /= 10;
            guess_digits[i] = guess_copy % 10;
            guess_copy /= 10;
        }

        for (i = 0; i < length; i++) {
            if (guess_digits[i] == secret_digits[i]) {
                bulls++;
            }
        }

        for (i = 0; i < length; i++) {
            for (j = 0; j < length; j++) {
                if (i != j && guess_digits[i] == secret_digits[j]) {
                    cows++;
                }
            }
        }

        printf("bulls: %d cows: %d\n", bulls, cows);

        if (bulls == length) {
            printf("guessed\n");
            break;
        }
    }

    printf("attempts: %d\n", attempts);

    return 0;
}