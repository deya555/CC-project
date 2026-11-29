// EXPECT: Semantic error: incompatible types: unexpected return value in a void method
public class Main {
    static void f() { return 5; }
    public static void main(String[] args) {
        f();
    }
}
