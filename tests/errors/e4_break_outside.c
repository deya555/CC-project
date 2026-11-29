// EXPECT: Semantic error: 'break' is only allowed inside a loop or switch
int main() {
    break;
    return 0;
}
