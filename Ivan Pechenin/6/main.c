#include <stdio.h>
#include <math.h>

typedef double (*math_fn)(double);
typedef double (*taylor_fn)(double x, int max_terms, double eps, int *used_terms);

typedef struct {
    const char *name;
    math_fn reference;
    taylor_fn approx;
} FuncEntry;

static double taylor_exp(double x, int max_terms, double eps, int *used_terms) {
    double term = 1.0;
    double sum = term;
    int k = 1;
    for (; k < max_terms; ++k) {
        term *= x / (double)k;
        sum += term;
        if (fabs(term) < eps) {
            k++;
            break;
        }
    }
    *used_terms = (max_terms == 0) ? 0 : (k > max_terms ? max_terms : k);
    return sum;
}

static double taylor_sin(double x, int max_terms, double eps, int *used_terms) {
    double term = x;
    double sum = term;
    int k = 1;
    for (; k < max_terms; ++k) {
        term *= -x * x / ((2.0 * k) * (2.0 * k + 1.0));
        sum += term;
        if (fabs(term) < eps) {
            k++;
            break;
        }
    }
    *used_terms = (max_terms == 0) ? 0 : (k > max_terms ? max_terms : k);
    return sum;
}

static double taylor_cos(double x, int max_terms, double eps, int *used_terms) {
    double term = 1.0;
    double sum = term;
    int k = 1;
    for (; k < max_terms; ++k) {
        term *= -x * x / ((2.0 * k - 1.0) * (2.0 * k));
        sum += term;
        if (fabs(term) < eps) {
            k++;
            break;
        }
    }
    *used_terms = (max_terms == 0) ? 0 : (k > max_terms ? max_terms : k);
    return sum;
}

static double taylor_atan_series(double x, int max_terms, double eps, int *used_terms) {
    if (fabs(x) > 1.0) {
        /* Для |x| > 1 ряд сходится медленно/расходится, используем math.h как fallback */
        *used_terms = 1;
        return atan(x);
    }
    double term = x;
    double sum = term;
    int k = 1;
    for (; k < max_terms; ++k) {
        term *= -x * x * (2.0 * k - 1.0) / (2.0 * k + 1.0);
        sum += term;
        if (fabs(term) < eps) {
            k++;
            break;
        }
    }
    *used_terms = (max_terms == 0) ? 0 : (k > max_terms ? max_terms : k);
    return sum;
}

int main(void) {
    FuncEntry funcs[4] = {
        {"sin(x)",  sin,   taylor_sin},
        {"cos(x)",  cos,   taylor_cos},
        {"exp(x)",  exp,   taylor_exp},
        {"atan(x)", atan,  taylor_atan_series}
    };

    int mode, idx;
    printf("Режим (1 - однократный, 2 - серийный): ");
    if (scanf("%d", &mode) != 1) return 1;

    printf("Функция (0-sin, 1-cos, 2-exp, 3-atan): ");
    if (scanf("%d", &idx) != 1 || idx < 0 || idx > 3) return 1;

    if (mode == 1) {
        double x, eps;
        int n_max, used = 0;
        printf("Введите x, eps (>= 1e-6), N (1..1000): ");
        if (scanf("%lf %lf %d", &x, &eps, &n_max) != 3) return 1;
        if (n_max < 1) n_max = 1;
        if (n_max > 1000) n_max = 1000;

        double ref = funcs[idx].reference(x);
        double est = funcs[idx].approx(x, n_max, eps, &used);

        printf("Функция: %s\n", funcs[idx].name);
        printf("Эталон:  %.10f\n", ref);
        printf("Оценка:  %.10f\n", est);
        printf("Разница: %.10e\n", fabs(est - ref));
        printf("Членов:  %d\n", used);
    } else if (mode == 2) {
        double x;
        int n_max;
        printf("Введите x и NMax (1..25): ");
        if (scanf("%lf %d", &x, &n_max) != 2) return 1;
        if (n_max < 1) n_max = 1;
        if (n_max > 25) n_max = 25;

        double ref = funcs[idx].reference(x);
        printf("Эталон %s: %.10f\n", funcs[idx].name, ref);
        printf("N\tОценка\t\tРазница\n");
        for (int n = 1; n <= n_max; ++n) {
            int used = 0;
            double est = funcs[idx].approx(x, n, 0.0, &used);
            printf("%d\t%.10f\t%.10e\n", n, est, fabs(est - ref));
        }
    }
    return 0;
}