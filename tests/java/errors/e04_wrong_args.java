// EXPECT: Semantic error: method 'add' expects 2 argument(s) but 1 were given
public class Main {
    static int add(int a, int b) { return a + b; }
    public static void main(String[] args) {
        int r = add(1);
    }
}
