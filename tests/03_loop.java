public class Main {
    public static void main(String[] args) {
        int sum = 0;
        for (int i = 1; i <= 10; i++)
            sum += i;
        System.out.println("sum 1..10 = " + sum);

        int n = 5, fact = 1;
        while (n > 1) {
            fact *= n;
            n--;
        }
        System.out.println("5! = " + fact);

        int k = 0;
        do {
            k += 3;
        } while (k < 10);
        System.out.println("k = " + k);

        for (int i = 0; i < 10; i++) {
            if (i == 3) continue;
            if (i == 7) break;
            System.out.print(i + " ");
        }
        System.out.println();

        for (int row = 1; row <= 3; row++) {
            for (int col = 1; col <= row; col++)
                System.out.print("*");
            System.out.println();
        }
    }
}