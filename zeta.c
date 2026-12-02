#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

double zeta_sum(double s, double eps) {
    double sum = 0.0;
    double term;
    unsigned long long n = 1;
    do {
        term = 1.0 / pow((double)n, s);
        sum += term;
        n++;
    } while (term >= eps);
    return sum;
}

bool *sieve(int limit) {
    bool *is_prime = malloc(((size_t)limit + 1) * sizeof(bool));
    if (!is_prime) return NULL;
    for (int i = 0; i <= limit; i++){
        is_prime[i] = true;
    }
    is_prime[0] = is_prime[1] = false;
    for (long long p = 2; p * p <= (long long)limit; p++) {
        if (is_prime[p]) {
            for (long long i = p * p; i <= (long long)limit; i += p){
                is_prime[i] = false;
            }
        }
    }
    return is_prime;
}

double zeta_euler_multi(double s, double eps) {
    int limit = 100000; 
    bool *is_prime = sieve(limit);
    if (!is_prime) return NAN;

    double res = 1.0;
    for (int p = 2; p <= limit; p++) {
        if (!is_prime[p]) continue;
        double factor = 1.0 / (1.0 - pow((double)p, -s));
        res *= factor;
        if ((factor - 1.0) < eps) break; 
    }
    free(is_prime);
    return res;
}

int main(void) {
    double s, eps;
    printf("Введите s (> 1): ");
    if (scanf("%lf", &s) != 1) return 1;
    if (s <= 1.0) { 
        fprintf(stderr, "s должно быть > 1\n"); 
        return 1; 
    }

    printf("Введите точность epsilon (> 0): ");
    if (scanf("%lf", &eps) != 1 || eps <= 0.0) {
        fprintf(stderr, "epsilon должно быть > 0\n"); 
        return 1;
    }

    printf("\nДля s = %g, eps = %g\n", s, eps);
    double z1 = zeta_sum(s, eps);
    printf("1) Через сумму:              %.12f\n", z1);
    double z2 = zeta_euler_multi(s, eps);
    printf("2) Через произведение Эйлера: %.12f\n", z2);
    printf("Разница: %.3e\n", fabs(z1 - z2));
    return 0;
}
