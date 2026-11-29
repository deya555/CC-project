// EXPECT: Semantic error: variable 'x' is already defined in method 'main' (Java forbids shadowing a local)
public class Main {
    public static void main(String[] args) {
        int x = 1;
        {
            int x = 2;
        }
    }
}
