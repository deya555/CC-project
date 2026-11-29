// EXPECT: Semantic error: a void function cannot return a value
void f() { return 5; }
int main() { f(); return 0; }
