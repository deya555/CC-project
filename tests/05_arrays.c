#include <stdio.h>

int total(int v[], int n) {
    int s = 0;
    int i;
    for (i = 0; i < n; i++)
        s += v[i];
    return s;
}

void sort(int v[], int n) {
    int i, j;
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - 1 - i; j++)
            if (v[j] > v[j + 1]) {
                int tmp = v[j];
                v[j] = v[j + 1];
                v[j + 1] = tmp;
            }
}

int counts[5];

int main() {
    int data[6] = {42, 7, 19, 3, 88, 25};
    int i;
    printf("total=%d\n", total(data, 6));
    sort(data, 6);
    for (i = 0; i < 6; i++)
        printf("%d ", data[i]);
    printf("\n");

    for (i = 0; i < 5; i++)
        counts[i] = i * i;
    printf("counts[4]=%d total=%d\n", counts[4], total(counts, 5));
    return 0;
}
