// EXPECT: Semantic error: bad operand types for the logical operator '&&': int and int (boolean expected)
public class Main {
    public static void main(String[] args) {
        int a = 5;
        int b = 3;
        if (a && b)
            a = 1;
    }
}
