// EXPECT: Semantic error: type mismatch in assignment to 'x': cannot convert float to int without an explicit cast
int main() {
    int x;
    x = 3.5;
    return 0;
}
