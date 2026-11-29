// EXPECT: Semantic error: 'a' is already declared in this scope
int main() {
    int a = 1;
    int a = 2;
    return 0;
}
