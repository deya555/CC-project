// EXPECT: Semantic error: invalid expression: logical operator '&&' needs bool operands, got int and int
int main() {
    int a = 5;
    int b = 3;
    if (a && b)
        a = 1;
    return 0;
}
