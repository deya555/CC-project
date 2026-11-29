// EXPECT: Semantic error: incompatible types: possible lossy conversion from double to int (use a cast)
public class Main {
    public static void main(String[] args) {
        int x = 3.5;
    }
}
