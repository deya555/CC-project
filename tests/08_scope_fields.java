public class Main {
    static int counter = 100;
    static double rate = 1.5;
    static final int LIMIT = 3;

    static void bump() {
        counter = counter + 1;
    }

    public static void main(String[] args) {
        int x = 1;
        System.out.println("x=" + x + " counter=" + counter);
        {
            int y = 2;
            System.out.println("inner y=" + y);
            {
                int z = 3;
                System.out.println("innermost z=" + z);
            }
        }
        {
            int y = 20;
            System.out.println("a different y=" + y);
        }
        bump();
        bump();
        System.out.println("counter=" + counter + " rate=" + rate + " limit=" + LIMIT);

        for (int i = 0; i < 2; i++) {
            int local = i * 10;
            System.out.println("local=" + local);
        }
        for (int i = 0; i < 1; i++) {
            System.out.println("second loop i=" + i);
        }
    }
}