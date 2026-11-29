#include <stdio.h>

int counter = 100;
double rate = 1.5;

void bump() {
    counter = counter + 1;
}

int main() {
    int x = 1;
    printf("x=%d counter=%d\n", x, counter);
    {
        int x = 2;
        printf("inner x=%d\n", x);
        {
            int x = 3;
            printf("innermost x=%d\n", x);
        }
        printf("inner again x=%d\n", x);
    }
    printf("outer x=%d\n", x);

    bump();
    bump();
    printf("counter=%d rate=%.1f\n", counter, rate);

    int i;
    for (i = 0; i < 2; i++) {
        int local = i * 10;
        printf("local=%d\n", local);
    }
    return 0;
}
