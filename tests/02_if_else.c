#include <stdio.h>

int classify(int n) {
    if (n < 0) {
        return -1;
    } else if (n == 0) {
        return 0;
    } else {
        return 1;
    }
}

int main() {
    int a = 15;
    int b = 4;
    if (a > b && b > 0)
        printf("a is bigger and b is positive\n");
    else
        printf("condition false\n");

    if (a % 2 == 0 || b % 2 == 0)
        printf("at least one is even\n");

    if (!(a == b))
        printf("a != b\n");

    printf("%d %d %d\n", classify(-7), classify(0), classify(99));

    /* dangling else binds to the nearest if */
    if (a > 100)
        if (b > 0)
            printf("never\n");
        else
            printf("inner else\n");
    printf("done\n");
    return 0;
}
