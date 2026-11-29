// EXPECT: TWO syntax errors, at line 5 and line 6: the parser recovers after the first one
public class Main {
    public static void main(String[] args) {
        int a = 5
        int b = 6;
        b = = 2;
    }
}
