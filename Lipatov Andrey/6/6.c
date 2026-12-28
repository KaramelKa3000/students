#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>

typedef double (*taylor_func)(double x, double precision, int max_terms, int *terms_used);

typedef double (*exact_func)(double x);

/*Ряды Тейлора*/

/*sin(x)*/
static double taylor_sin(double x, double precision, int max_terms, int *terms_used) {
    double sum = 0.0;
    double term = x;   
    int k;

    for (k = 0; k < max_terms; k++) {
        sum += term;
        (*terms_used)++;
        term *= -x * x / ((double)(2 * k + 2) * (2 * k + 3));
        if (fabs(term) < precision) {
            break;   
        }
    }
    return sum;
}

/*cos(x)*/
static double taylor_cos(double x, double precision, int max_terms, int *terms_used) {
    double sum = 0.0;
    double term = 1.0;   
    int k;

    for (k = 0; k < max_terms; k++) {
        sum += term;
        (*terms_used)++;
        term *= -x * x / ((double)(2 * k + 1) * (2 * k + 2));
        if (fabs(term) < precision) {
            break;
        }
    }
    return sum;
}

/*exp(x)*/
static double taylor_exp(double x, double precision, int max_terms, int *terms_used) {
    double sum = 0.0;
    double term = 1.0;  
    int k;

    for (k = 0; k < max_terms; k++) {
        sum += term;
        (*terms_used)++;
        term *= x / (k + 1);
        if (fabs(term) < precision) {
            break;
        }
    }
    return sum;
}

/*tg(x)*/
static double taylor_tan(double x, double precision, int max_terms, int *terms_used) {
    double sum_sin = 0.0, sum_cos = 0.0;
    double term_sin = x, term_cos = 1.0;
    int k;

    for (k = 0; k < max_terms; k++) {
        sum_sin += term_sin;
        sum_cos += term_cos;
        (*terms_used)++;
        term_sin *= -x * x / ((double)(2 * k + 2) * (2 * k + 3));
        term_cos *= -x * x / ((double)(2 * k + 1) * (2 * k + 2));
        if (fabs(term_sin) < precision && fabs(term_cos) < precision) {
            break;
        }
    }
    return sum_sin / sum_cos;
}

static const taylor_func taylor_list[4] = { taylor_sin, taylor_cos, taylor_exp, taylor_tan };
static const exact_func   exact_list[4]   = { sin,        cos,        exp,        tan };
static const char        *func_names[4]   = { "sin(x)",  "cos(x)",   "exp(x)",   "tg(x)" };

static void flush_line(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static int choose_function(void) {
    int f, i;

    printf("Choose function:\n");
    for (i = 0; i < 4; i++) {
        printf("  %d - %s\n", i + 1, func_names[i]);
    }

    while (1) {
        printf("Your choice: ");
        if (scanf("%d", &f) == 1 && f >= 1 && f <= 4) {
            flush_line();
            return f - 1;
        }
        flush_line();
        printf("Please enter a number from 1 to 4.\n");
    }
}

/*Режим 1: однократный расчёт*/

static void mode1(void) {
    int f = choose_function();
    double x, precision, approx, exact;
    int n, terms;

    printf("Enter x: ");
    while (scanf("%lf", &x) != 1) {
        flush_line();
        printf("Please enter a number: ");
    }
    flush_line();

    printf("Enter precision (>= 0.000001): ");
    while (scanf("%lf", &precision) != 1 || precision < 0.000001) {
        flush_line();
        printf("Precision must be >= 0.000001, try again: ");
    }
    flush_line();

    printf("Enter max number of terms N (1..1000): ");
    while (scanf("%d", &n) != 1 || n < 1 || n > 1000) {
        flush_line();
        printf("N must be between 1 and 1000, try again: ");
    }
    flush_line();

    terms = 0;
    approx = taylor_list[f](x, precision, n, &terms);
    exact = exact_list[f](x);

    printf("\n--- Results for %s ---\n", func_names[f]);
    printf("Reference value:     %.10f\n", exact);
    printf("Taylor approximation: %.10f\n", approx);
    printf("Difference:           %.10f\n", fabs(approx - exact));
    printf("Terms used:           %d\n", terms);
}

/*Режим 2: серийный эксперимент*/

static void mode2(void) {
    int f = choose_function();
    double x, exact;
    int nmax, k;

    printf("Enter x: ");
    while (scanf("%lf", &x) != 1) {
        flush_line();
        printf("Please enter a number: ");
    }
    flush_line();

    printf("Enter number of experiments NMax (1..25): ");
    while (scanf("%d", &nmax) != 1 || nmax < 1 || nmax > 25) {
        flush_line();
        printf("NMax must be between 1 and 25, try again: ");
    }
    flush_line();

    exact = exact_list[f](x);
    printf("\nReference value of %s: %.10f\n\n", func_names[f], exact);

    printf("Terms | Approximation    | Difference\n");
    printf("------+------------------+-----------\n");

    for (k = 1; k <= nmax; k++) {
        double approx;
        int terms = 0;

        approx = taylor_list[f](x, 0.0, k, &terms);
        printf("%5d | %.10f | %.10f\n", k, approx, fabs(approx - exact));
    }
}

int main(void) {
    int mode;

    printf("=== Taylor series calculator ===\n");
    printf("Mode 1: single calculation.\n");
    printf("Mode 2: series experiment.\n");

    while (1) {
        printf("\nChoose mode (1, 2 or 0 to exit): ");
        if (scanf("%d", &mode) != 1) {
            flush_line();
            printf("Please enter a number.\n");
            continue;
        }
        flush_line();

        if (mode == 0) {
            printf("Bye!\n");
            break;
        }
        else if (mode == 1) {
            mode1();
        }
        else if (mode == 2) {
            mode2();
        }
        else {
            printf("Invalid mode. Choose 1, 2 or 0.\n");
        }
    }

    return 0;
}