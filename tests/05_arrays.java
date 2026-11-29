public class Main {
    static int total(int[] v) {
        int s = 0;
        for (int i = 0; i < v.length; i++)
            s += v[i];
        return s;
    }

    static void sort(int[] v) {
        for (int i = 0; i < v.length - 1; i++)
            for (int j = 0; j < v.length - 1 - i; j++)
                if (v[j] > v[j + 1]) {
                    int tmp = v[j];
                    v[j] = v[j + 1];
                    v[j + 1] = tmp;
                }
    }

    static int[] counts = new int[5];

    public static void main(String[] args) {
        int[] data = {42, 7, 19, 3, 88, 25};
        System.out.println("total=" + total(data));
        sort(data);
        for (int x : data)
            System.out.print(x + " ");
        System.out.println();

        for (int i = 0; i < counts.length; i++)
            counts[i] = i * i;
        System.out.println("counts[4]=" + counts[4] + " total=" + total(counts));

        double[] prices = new double[3];
        prices[0] = 1.5;
        prices[1] = 2;
        System.out.println(prices[0] + prices[1] + prices[2]);
    }
}