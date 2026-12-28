#include <stdio.h>
#include <math.h>
#include <string.h>


typedef enum {
    KING,    /* король  */
    QUEEN,   /* ферзь   */
    ROOK,    /* ладья   */
    BISHOP,  /* слон    */
    KNIGHT,  /* конь    */
    NUM_FIGURES
} Figure;
const char *figureNames[NUM_FIGURES] = {
    "king", "queen", "rock", "bishop", "knight"
};
int canMove(Figure f, int x1, int y1, int x2, int y2)
{
    /* Клетки должны быть различны */
    if (x1 == x2 && y1 == y2)
        return 0;

    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);

    switch (f) {
        case KING:
            return (dx <= 1 && dy <= 1);

        case QUEEN:
            return (dx == 0 || dy == 0 || dx == dy);

        case ROOK:
            return (dx == 0 || dy == 0);

        case BISHOP:
            return (dx == dy && dx > 0);

        case KNIGHT:
            return ((dx == 1 && dy == 2) || (dx == 2 && dy == 1));

        default:
            return 0;
    }
}

/* Ввод клетки на шахматной доске, например "f2".
   Возвращает 1 при успехе, координаты в *x, *y. */
int readCell(const char *prompt, int *x, int *y)
{
    char buf[32];
    printf("%s", prompt);
    if (scanf("%31s", buf) != 1)
        return 0;

    if (strlen(buf) < 2)
        return 0;

    char file = buf[0];
    char rank = buf[1];

    if (file < 'a' || file > 'h' || rank < '1' || rank > '8')
        return 0;

    *x = file - 'a';   /* 0..7 */
    *y = rank - '1';   /* 0..7 */
    return 1;
}
int chooseFigure(void)
{
    int n;
    printf("Choose figure:\n");
    for (int i = 0; i < NUM_FIGURES; i++)
        printf("  %d - %s\n", i + 1, figureNames[i]);
    printf("Your choice:");

    if (scanf("%d", &n) != 1)
        return -1;
    if (n < 1 || n > NUM_FIGURES)
        return -1;
    return n - 1;
}
int main(void)
{
    int x1, y1, x2, y2;

    if (!readCell("K1 (f.e., a5): ", &x1, &y1)) {
        printf("Error\n");
        return 1;
    }
    if (!readCell("K2 (f.e., d7): ", &x2, &y2)) {
        printf("Error\n");
        return 1;
    }
    if (x1 == x2 && y1 == y2) {
        printf("Error\n");
        return 1;
    }

    int fig = chooseFigure();
    if (fig < 0) {
        printf("Error\n");
        return 1;
    }

    Figure chosen = (Figure)fig;

    if (canMove(chosen, x1, y1, x2, y2)) {
        printf("\nYes, %s can.\n",
               figureNames[chosen]);
    } else {
        printf("\nNo, %s can't.\n",
               figureNames[chosen]);
        printf("Other figuras:\n");

        int found = 0;
        for (int i = 0; i < NUM_FIGURES; i++) {
            if (i == fig) continue;               /* выбранную не выводим */
            if (canMove((Figure)i, x1, y1, x2, y2)) {
                printf("  - %s\n", figureNames[i]);
                found = 1;
            }
        }
        if (!found)
            printf("Everyone can't\n");
    }

    return 0;
}