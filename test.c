#include <stdio.h>

int global_seed = 42;

double compute(double factor) {
    int values[4] = {10, 20, 30, 40};
    int offset = -15;
    return (values[1] + offset) * factor;
}

int main() {
    double pi_approx = 3.14159;
    double result = compute(pi_approx);
    printf("Global seed is %d, Computed result: %.2f\n", global_seed, result);
    return 0;
}
