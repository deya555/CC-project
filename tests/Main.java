public class Main {
    static int factorial(int n) {
        if (n <= 1) return 1;
        return n * factorial(n - 1);
    }

    static int fib(int n) {
        if (n < 2) return n;
        return fib(n - 1) + fib(n - 2);
    }

    static int gcd(int a, int b) {
        while (b != 0) {
            int t = a % b;
            a = b;
            b = t;
        }
        return a;
    }

    static double average(int a, int b) {
        return (a + b) / 2.0;
    }

    static void greet(int times) {
        for (int i = 0; i < times; i++)
            System.out.println("hello " + i);
    }

    static boolean isEven(int n) {
        if (n == 0) return true;
        return isOdd(n - 1);
    }

    static boolean isOdd(int n) {
        if (n == 0) return false;
        return isEven(n - 1);
    }

    public static void main(String[] args) {
        System.out.println("fact(6)=" + factorial(6) + " fib(15)=" + fib(15) + " gcd(48,18)=" + gcd(48, 18));
        System.out.println("avg=" + average(7, 10));
        greet(2);
        System.out.println("even(10)=" + isEven(10) + " odd(7)=" + isOdd(7));
    }
}