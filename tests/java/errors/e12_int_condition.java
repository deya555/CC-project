// EXPECT: Semantic error: incompatible types: int cannot be converted to boolean (while condition)
public class Main {
    public static void main(String[] args) {
        int n = 3;
        while (n) {
            n = n - 1;
        }
    }
}
