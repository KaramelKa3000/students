#include <math.h>
#include "taylor.h"

double taylor_exp(double x, double esp, int n_max, int* used_n) {
    
    double sum = 0;
    int ammount = 0;
    double term = 1;

    while (ammount < n_max && fabs(term) > esp) {
        sum += term;
        ammount++;
        term = term * (x)/(ammount);
    }

    *used_n = ammount;
    return sum;
}
double taylor_sqrt(double x, double esp, int n_max, int* used_n ) {
    double sum = 0;
    double term = 1;
    int ammount = 0;

    while ((ammount < n_max ) && (fabs(term) > esp)) {
        
        ammount++;
        sum += term;
        term *= (3.0 - 2.0*ammount)/(2.0*ammount)*x;
    }
    *used_n = ammount;
    return sum;
    
}   
double taylor_sin(double x, double esp, int n_max, int* used_n ) {
    double sum = 0;
    double term = x;
    int ammount = 0;

    while ((ammount < n_max ) && (fabs(term) > esp)) {
        sum += term;
        ammount++;
        term *= -x*x/(2*ammount*(2*ammount + 1));
    }
    *used_n = ammount;
    return sum;
    
}

double taylor_cos(double x, double esp, int n_max, int* used_n ) {
    double sum = 0;
    double term = 1;
    int ammount = 0;

    while ((ammount < n_max ) && (fabs(term) > esp)) {
        sum += term;
        ammount++;
        term *= -x*x/((2*ammount)*(2*ammount - 1));
    }
    *used_n = ammount;
    return sum;
    
}

 

double rit_sqrt(double x) {
    return sqrt(1+x);
    }