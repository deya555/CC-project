// EXPECT: Semantic error: 'y' is not declared
#include <stdio.h>
int main() {
    int x = 5;
    x = y + 1;
    return 0;
}
