// EXPECT: Semantic error: incompatible types: double cannot be converted to boolean
public class Main {
    public static void main(String[] args) {
        boolean b = 5 + 3.2;
    }
}
