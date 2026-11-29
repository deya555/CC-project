// EXPECT: Semantic error: bad operand types for '-': String and int (numeric expected)
public class Main {
    public static void main(String[] args) {
        String s = "a";
        System.out.println(s - 1);
    }
}
