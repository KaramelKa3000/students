#include <math.h>
#include <stdio.h>

double Integral(double (*f)(double), double from, double to, double step) {
    double sum = 0.0;
    if (step <= 0.0) return 0.0;

    for (double x = from; x < to; x += step) {
        double h = (x + step <= to) ? step : (to - x);
        sum += 0.5 * (f(x) + f(x + h)) * h;
    }
    return sum;
}

int main(void) {
    double res = Integral(sin, 0.0, 3.141592653589793 / 4.0, 0.0001);
    printf("Result: %lf\n", res);
    return 0;
}