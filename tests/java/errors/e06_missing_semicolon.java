// EXPECT: Syntax error at line 5 (reported where the parser notices the missing semicolon)
public class Main {
    public static void main(String[] args) {
        int x = 5
        System.out.println(x);
    }
}
