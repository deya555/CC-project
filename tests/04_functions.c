#include <stdio.h>

int factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

int fib(int n) {
    if (n < 2) return n;
    return fib(n - 1) + fib(n - 2);
}

int gcd(int a, int b) {
    while (b != 0) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}

double average(int a, int b) {
    return (a + b) / 2.0;
}

void greet(int times) {
    int i;
    for (i = 0; i < times; i++)
        printf("hello %d\n", i);
}

int is_even(int n);

int is_odd(int n) {
    if (n == 0) return 0;
    return is_even(n - 1);
}

int is_even(int n) {
    if (n == 0) return 1;
    return is_odd(n - 1);
}

int main() {
    printf("fact(6)=%d fib(15)=%d gcd(48,18)=%d\n", factorial(6), fib(15), gcd(48, 18));
    printf("avg=%.2f\n", average(7, 10));
    greet(2);
    printf("even(10)=%d odd(7)=%d\n", is_even(10), is_odd(7));
    return 0;
}
