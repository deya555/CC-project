// EXPECT: TWO syntax errors reported (line 3 and line 5): the parser recovers after the first one
int main() {
    int a = 5
    int b = 6;
    b = = 2;
    return 0;
}
