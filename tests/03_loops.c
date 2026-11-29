#include <stdio.h>

int main() {
    int i, sum = 0;

    for (i = 1; i <= 10; i++)
        sum += i;
    printf("sum 1..10 = %d\n", sum);

    int n = 5, fact = 1;
    while (n > 1) {
        fact *= n;
        n--;
    }
    printf("5! = %d\n", fact);

    int k = 0;
    do {
        k += 3;
    } while (k < 10);
    printf("k = %d\n", k);

    for (i = 0; i < 10; i++) {
        if (i == 3) continue;
        if (i == 7) break;
        printf("%d ", i);
    }
    printf("\n");

    int row, col;
    for (row = 1; row <= 3; row++) {
        for (col = 1; col <= row; col++)
            printf("*");
        printf("\n");
    }

    for (int j = 10; j > 0; j -= 3)
        printf("j=%d ", j);
    printf("\n");
    return 0;
}
