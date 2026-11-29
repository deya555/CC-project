// EXPECT: Semantic error: not a statement
public class Main {
    public static void main(String[] args) {
        int x = 1;
        x + 1;
    }
}
