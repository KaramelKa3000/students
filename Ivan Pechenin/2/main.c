#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static void flush_line(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

int main(void) {
    int mode;
    srand((unsigned)time(NULL));

    printf("Выберите режим (1 - угадывает пользователь, 2 - угадывает программа): ");
    if (scanf("%d", &mode) != 1) return 1;

    if (mode == 1) {
        int secret = rand() % 1000 + 1;
        int guess = 0, attempts = 0;

        while (guess != secret) {
            printf("Ваш вариант (1..1000): ");
            if (scanf("%d", &guess) != 1) {
                flush_line();
                continue;
            }
            attempts++;
            if (secret > guess)      printf("загаданное число больше\n");
            else if (secret < guess) printf("загаданное число меньше\n");
            else                     printf("угадали\n");
        }
        printf("Попыток: %d\n", attempts);
    } else if (mode == 2) {
        int secret;
        printf("Загадайте число от 1 до 1000: ");
        if (scanf("%d", &secret) != 1 || secret < 1 || secret > 1000) return 1;
        flush_line();

        int low = 1, high = 1000, attempts = 0;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            char ans;
            attempts++;
            printf("Попытка #%d: %d (>, < или =): ", attempts, mid);
            if (scanf(" %c", &ans) != 1) return 1;
            flush_line();

            if (ans == '=') {
                printf("Угадал за %d попыток.\n", attempts);
                break;
            } else if (ans == '>') {
                low = mid + 1;
            } else if (ans == '<') {
                high = mid - 1;
            }
        }
    }
    return 0;
}