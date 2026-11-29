#include <stdio.h>

int main() {
    double x = 7.5, y = 2.0;
    int a = 17, b = 5;

    printf("%.2f %.2f %.2f %.2f\n", x + y, x - y, x * y, x / y);
    printf("%d %d %d %d\n", a + b, a - b, a * b, a / b);
    printf("%d %d\n", a % b, -a % b);
    printf("int/float: %.3f\n", a / 2.0);
    printf("cast: %d %.1f\n", (int)x, (double)a);

    a += 3; b *= 2;
    printf("%d %d\n", a, b);
    a++; ++a; b--;
    printf("%d %d\n", a, b);
    int c = a++ + ++b;
    printf("c=%d a=%d b=%d\n", c, a, b);

    int big = 1000000;
    printf("%d\n", big * 1000);
    printf("%d %d %d\n", 3 < 4, 3 >= 4, 2 == 2);
    printf("%5d|%-5d|%05d\n", 42, 42, 42);
    printf("%x %o\n", 255, 8);
    return 0;
}
