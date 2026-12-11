#include "function.h"

int main(void)
{
    double a;
    double b;
    int n;
    double epsilon;
    int method;
    int choice;

    double integralByN;
    double integralByEps;
    int requiredN;

    const char *methodNames[] = {
        "",
        "Left Rectangles",
        "Right Rectangles",
        "Trapezoids",
        "Simpson's Method (Parabolas)"
    };

    while (1)
    {
        printf("\n=== Numerical Integration (Variant 17: f(x) = 1 / (2x + 1.5)) ===\n");
        printf("1. Calculate integral\n");
        printf("0. Exit\n");

        choice = (int)readDouble("Select action: ");

        if (choice == 0)
        {
            printf("Program finished.\n");
            break;
        }

        if (choice != 1)
        {
            printf("Error: invalid menu choice.\n");
            continue;
        }

        // Введення меж інтегрування (за варіантом 17: a = 0, b = 5).
        a = readDouble("Enter left boundary a (variant 17 -> 0): ");
        b = readDouble("Enter right boundary b (variant 17 -> 5): ");

        if (a >= b)
        {
            printf("Error: left boundary must be less than right boundary.\n");
            continue;
        }

        // Перевірка особливої точки знаменника 2x + 1.5 = 0 -> x = -0.75.
        if (a <= -0.75 && b >= -0.75)
        {
            printf("Error: function has a discontinuity at x = -0.75 inside [a, b].\n");
            continue;
        }

        // Введення кількості проміжків розбиття.
        n = readPositiveInt("Enter number of intervals n: ");

        // Введення допустимої похибки в межах [0.00001; 0.001].
        while (1)
        {
            epsilon = readDouble("Enter measurement error epsilon (0.00001 <= eps <= 0.001): ");
            if (epsilon >= 0.00001 && epsilon <= 0.001)
            {
                break;
            }
            printf("Error: epsilon must be between 0.00001 and 0.001.\n");
        }

        // Вибір методу інтегрування.
        while (1)
        {
            printf("\nChoose integration method:\n");
            printf("  1 - Left Rectangles\n");
            printf("  2 - Right Rectangles\n");
            printf("  3 - Trapezoids\n");
            printf("  4 - Simpson's Method (Parabolas)\n");

            method = readPositiveInt("Your choice (1-4): ");
            if (method >= 1 && method <= 4)
            {
                break;
            }
            printf("Error: enter a number from 1 to 4.\n");
        }

        // Для методу Сімпсона коригуємо непарне n до парного.
        if (method == 4 && n % 2 != 0)
        {
            n++;
            printf("Note: Simpson's method requires even n. Adjusted to n = %d.\n", n);
        }

        // 1. Розрахунок при заданому n.
        integralByN = calculateIntegral(a, b, n, method);
        printf("\n[Result for fixed n]");
        printResult(methodNames[method], a, b, n, integralByN);

        // 2. Підбір N для заданої похибки epsilon.
        requiredN = findRequiredN(a, b, epsilon, method, &integralByEps);
        printf("\n[Result for required precision epsilon = %.6f]", epsilon);
        printResult(methodNames[method], a, b, requiredN, integralByEps);
    }

    return 0;
}
