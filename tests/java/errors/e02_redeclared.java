// EXPECT: Semantic error: variable 'a' is already defined in this scope
public class Main {
    public static void main(String[] args) {
        int a = 1;
        int a = 2;
    }
}
