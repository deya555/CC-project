// EXPECT: Semantic error: scope violation: 'y' is used outside the block where it was declared
int main() {
    if (true) {
        int y = 1;
    }
    y = 2;
    return 0;
}
