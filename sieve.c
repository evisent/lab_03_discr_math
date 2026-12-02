#include <stdio.h>
#include <stdlib.h>

#define N 10000000

int *phi;
int *tau;
int *deg;   // массив deg хранит степень минимального простого делителя числа i
signed char *mu;
int *primes;
int primes_cnt = 0;

void linear_sieve(int n) {
    phi = (int*)malloc((n + 1) * sizeof(int));
    tau = (int*)malloc((n + 1) * sizeof(int));
    deg = (int*)malloc((n + 1) * sizeof(int));
    mu = (signed char*)malloc((n + 1) * sizeof(signed char));
    primes = (int*)malloc((n + 1) * sizeof(int));

    phi[1] = 1;
    tau[1] = 1;
    mu[1] = 1;
    deg[1] = 0;

    for (int i = 2; i <= n; ++i) {
        if (deg[i] == 0) {      // i - простое 
            primes[primes_cnt++] = i;
            mu[i] = -1;
            phi[i] = i - 1;
            tau[i] = 2;
            deg[i] = 1;
        }
        
        for (int j = 0; j < primes_cnt && i * primes[j] <= n; ++j) {
            int p = primes[j];
            int next = i * p;

            if (i % p == 0) {
                mu[next] = 0;
                phi[next] = phi[i] * p;
                tau[next] = tau[i] / (deg[i] + 1) * (deg[i] + 2);
                deg[next] = deg[i] + 1;
                break;
            } else {
                mu[next] = -mu[i];
                phi[next] = phi[i] * (p - 1);
                tau[next] = tau[i] * 2;
                deg[next] = 1;
            }
        }
    }
}

void print_results() {
    printf("Значения для первых 20 чисел:\n");
    printf("%-5s | %-5s | %-5s | %-5s\n", "n", "mu(n)", "phi(n)", "tau(n)");
    printf("-----------------------------------\n");
    for (int i = 1; i <= 20; ++i) {
        printf("%-5d | %-5d | %-5d | %-5d\n", i, mu[i], phi[i], tau[i]);
    }
    
    int test_n = 1000; 
    if (test_n <= N) {
        printf("\nДля n = %d:\n", test_n);
        printf("mu = %d, phi = %d, tau = %d\n", mu[test_n], phi[test_n], tau[test_n]);
    }
}

int main() {
    printf("Запуск решета для N = %d...\n", N);
    linear_sieve(N);
    
    print_results();

    free(phi);
    free(tau);
    free(deg);
    free(mu);
    free(primes);

    return 0;
}