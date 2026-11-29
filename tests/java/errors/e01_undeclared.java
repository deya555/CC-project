// EXPECT: Semantic error: cannot find symbol 'y'
public class Main {
    public static void main(String[] args) {
        int x = 5;
        x = y + 1;
    }
}
