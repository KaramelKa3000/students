#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    PIECE_KING = 1,
    PIECE_QUEEN,
    PIECE_ROOK,
    PIECE_BISHOP,
    PIECE_KNIGHT
} Piece;

static int parse_square(const char *s, int *col, int *row) {
    if (strlen(s) != 2) return 0;
    if (s[0] < 'a' || s[0] > 'h') return 0;
    if (s[1] < '1' || s[1] > '8') return 0;
    *col = s[0] - 'a' + 1;
    *row = s[1] - '1' + 1;
    return 1;
}

static int can_move(Piece p, int c1, int r1, int c2, int r2) {
    int dc = abs(c2 - c1);
    int dr = abs(r2 - r1);
    if (dc == 0 && dr == 0) return 0;

    switch (p) {
        case PIECE_KING:   return dc <= 1 && dr <= 1;
        case PIECE_ROOK:   return dc == 0 || dr == 0;
        case PIECE_BISHOP: return dc == dr;
        case PIECE_QUEEN:  return (dc == 0 || dr == 0) || (dc == dr);
        case PIECE_KNIGHT: return (dc == 1 && dr == 2) || (dc == 2 && dr == 1);
        default:           return 0;
    }
}

static const char *piece_name(Piece p) {
    switch (p) {
        case PIECE_KING:   return "король";
        case PIECE_QUEEN:  return "ферзь";
        case PIECE_ROOK:   return "ладья";
        case PIECE_BISHOP: return "слон";
        case PIECE_KNIGHT: return "конь";
        default:           return "неизвестно";
    }
}

int main(void) {
    char k1[8], k2[8];
    int choice;

    printf("Введите K1 и K2 (например e2 e4): ");
    if (scanf("%7s %7s", k1, k2) != 2) return 1;

    int c1, r1, c2, r2;
    if (!parse_square(k1, &c1, &r1) || !parse_square(k2, &c2, &r2)) {
        printf("Некорректные координаты клетки.\n");
        return 1;
    }
    if (c1 == c2 && r1 == r2) {
        printf("Клетки должны быть различными.\n");
        return 1;
    }

    printf("Фигура (1-король, 2-ферзь, 3-ладья, 4-слон, 5-конь): ");
    if (scanf("%d", &choice) != 1 || choice < 1 || choice > 5) return 1;

    Piece selected = (Piece)choice;
    if (can_move(selected, c1, r1, c2, r2)) {
        printf("Да, %s может перейти из %s в %s за один ход.\n",
               piece_name(selected), k1, k2);
    } else {
        printf("Нет, %s не может перейти за один ход.\n", piece_name(selected));
        int found = 0;
        printf("Могут сделать это: ");
        for (int p = PIECE_KING; p <= PIECE_KNIGHT; ++p) {
            if ((Piece)p != selected && can_move((Piece)p, c1, r1, c2, r2)) {
                if (found) printf(", ");
                printf("%s", piece_name((Piece)p));
                found = 1;
            }
        }
        if (!found) printf("никто");
        printf("\n");
    }
    return 0;
}