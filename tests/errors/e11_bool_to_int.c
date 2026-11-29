// EXPECT: Semantic error: type mismatch in initialisation of 'x': cannot convert bool to int
int main() {
    int x = true;
    return 0;
}
