public class Main {
    static void describe(int d) {
        switch (d) {
            case 1:
                System.out.println("Monday");
                break;
            case 2:
                System.out.println("Tuesday");
                break;
            case 6:
            case 7:
                System.out.println("Weekend");
                break;
            default:
                System.out.println("Midweek or invalid");
        }
    }

    public static void main(String[] args) {
        for (int i = 1; i <= 8; i++)
            describe(i);

        switch (3) {
            case 3:
                System.out.print("fall ");
            case 4:
                System.out.println("through");
                break;
            case 5:
                System.out.println("not reached");
        }

        char grade = 'B';
        switch (grade) {
            case 'A':
                System.out.println("top");
                break;
            case 'B':
                System.out.println("good");
                break;
            default:
                System.out.println("other");
        }
    }
}