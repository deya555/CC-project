// EXPECT: Semantic error: type mismatch: while condition must be bool, got int
int main() {
    int n = 3;
    while (n) {
        n = n - 1;
    }
    return 0;
}
