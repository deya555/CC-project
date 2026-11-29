// EXPECT: Semantic error: printf format has 2 conversion(s) but 1 argument(s) were given
#include <stdio.h>
int main() {
    printf("%d %d\n", 1);
    return 0;
}
