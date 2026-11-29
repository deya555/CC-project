public class Main {
    static int classify(int n) {
        if (n < 0) {
            return -1;
        } else if (n == 0) {
            return 0;
        } else {
            return 1;
        }
    }

    public static void main(String[] args) {
        int a = 15;
        int b = 4;
        if (a > b && b > 0)
            System.out.println("a is bigger and b is positive");
        else
            System.out.println("condition false");

        if (a % 2 == 0 || b % 2 == 0)
            System.out.println("at least one is even");

        boolean same = a == b;
        if (!same)
            System.out.println("a != b");

        System.out.println(classify(-7) + " " + classify(0) + " " + classify(99));

        if (a > 100)
            if (b > 0)
                System.out.println("never");
            else
                System.out.println("inner else");
        System.out.println("done");
    }
}