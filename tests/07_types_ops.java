public class Main {
    public static void main(String[] args) {
        double x = 7.5, y = 2.0;
        int a = 17, b = 5;

        System.out.println(x + y);
        System.out.println(x * y);
        System.out.println(a / b);
        System.out.println(a % b);
        System.out.println(-a % b);
        System.out.println(a / 2.0);
        System.out.println((int) x);
        System.out.println((double) a);

        a += 3;
        b *= 2;
        a++;
        ++a;
        b--;
        System.out.println(a + " " + b);
        int c = a++ + ++b;
        System.out.println("c=" + c + " a=" + a + " b=" + b);

        boolean ok = a > b && b > 0 || a == 0;
        System.out.println(ok);
        System.out.println(3 < 4);

        String name = "Java";
        String greeting = "Hello " + name + "!";
        System.out.println(greeting);
        name += " rocks";
        System.out.println(name);

        char ch = 'a';
        char next = 66;
        int code = ch;
        System.out.println(ch);
        System.out.println(next);
        System.out.println(code);
    }
}