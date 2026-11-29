// EXPECT: Semantic error: scope violation: cannot find symbol 'y' here, it was declared at line 5 ...
public class Main {
    public static void main(String[] args) {
        if (true) {
            int y = 1;
        }
        y = 2;
    }
}
