// EXPECT: Semantic error: function 'add' expects 2 argument(s) but 1 were given
int add(int a, int b) { return a + b; }
int main() {
    int r = add(1);
    return 0;
}
