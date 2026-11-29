// EXPECT: Semantic error: type mismatch in initialisation of 'b': cannot convert float to bool
int main() {
    bool b = 5 + 3.2;
    return 0;
}
