#include <stdio.h>
#include <ctype.h>

int main(void) {
    int ch;
    int in_word = 0, in_number = 0;
    long words = 0, numbers = 0;

    printf("Введите строку (завершение по Enter):\n");
    while ((ch = getchar()) != '\n' && ch != EOF) {
        unsigned char uch = (unsigned char)ch;
        if (ch == ' ' || ch == '\t') {
            in_word = 0;
            in_number = 0;
        } else if (isdigit(uch)) {
            if (!in_number) {
                numbers++;
                in_number = 1;
            }
            in_word = 0;
        } else if (isalpha(uch) || uch >= 128) {
            /* Для ASCII-латиницы сработает везде; для UTF-8 на Linux/macOS
               корректный разбор кириллицы требует wchar_t / ICU. */
            if (!in_word) {
                words++;
                in_word = 1;
            }
            in_number = 0;
        } else {
            in_word = 0;
            in_number = 0;
        }
    }

    printf("Слов: %ld, чисел: %ld\n", words, numbers);
    return 0;
}