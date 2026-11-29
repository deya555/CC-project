#include <stdio.h>

void describe(int d) {
    switch (d) {
        case 1:
            printf("Monday\n");
            break;
        case 2:
            printf("Tuesday\n");
            break;
        case 6:
        case 7:
            printf("Weekend\n");
            break;
        default:
            printf("Midweek or invalid\n");
    }
}

int main() {
    int i;
    for (i = 1; i <= 8; i++)
        describe(i);

    switch (3) {
        case 3:
            printf("fall ");
        case 4:
            printf("through\n");
            break;
        case 5:
            printf("not reached\n");
    }
    return 0;
}
