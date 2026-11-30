#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Function to calculate factorial
unsigned long long factorial(int n)
{
    unsigned long long fact = 1;

    for (int i = 1; i <= n; i++)
    {
        fact *= i;
    }

    return fact;
}

int main()
{
    int choice;
    double num1, num2, result;
    int n;

    printf("\n================================\n");
    printf("       SMART CALCULATOR\n");
    printf("================================\n");

    while (1)
    {
        printf("\n--------- MENU ---------\n");
        printf("1. Addition (+)\n");
        printf("2. Subtraction (-)\n");
        printf("3. Multiplication (*)\n");
        printf("4. Division (/)\n");
        printf("5. Modulus (%%)\n");
        printf("6. Power (x^y)\n");
        printf("7. Square Root\n");
        printf("8. Percentage\n");
        printf("9. Factorial (!)\n");
        printf("10. Exit\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Please enter a number.\n");
            return 1;
        }

        if (choice == 10)
        {
            printf("\nThank you for using Smart Calculator!\n");
            break;
        }

        switch (choice)
        {
            case 1:
                printf("Enter two numbers: ");
                if (scanf("%lf %lf", &num1, &num2) != 2)
                    return 1;

                result = num1 + num2;
                printf("Result = %.2lf\n", result);
                break;

            case 2:
                printf("Enter two numbers: ");
                if (scanf("%lf %lf", &num1, &num2) != 2)
                    return 1;

                result = num1 - num2;
                printf("Result = %.2lf\n", result);
                break;

            case 3:
                printf("Enter two numbers: ");
                if (scanf("%lf %lf", &num1, &num2) != 2)
                    return 1;

                result = num1 * num2;
                printf("Result = %.2lf\n", result);
                break;

            case 4:
                printf("Enter two numbers: ");
                if (scanf("%lf %lf", &num1, &num2) != 2)
                    return 1;

                if (num2 == 0)
                {
                    printf("Error! Division by zero is not allowed.\n");
                }
                else
                {
                    result = num1 / num2;
                    printf("Result = %.2lf\n", result);
                }
                break;

            case 5:
                printf("Enter two integers: ");
                if (scanf("%lf %lf", &num1, &num2) != 2)
                    return 1;

                if (num2 == 0 || num1 != (int)num1 ||
                    num2 != (int)num2)
                {
                    printf("Error! Modulus requires integers and non-zero divisor.\n");
                }
                else
                {
                    printf("Result = %d\n",
                           (int)num1 % (int)num2);
                }
                break;

            case 6:
                printf("Enter base and exponent: ");
                if (scanf("%lf %lf", &num1, &num2) != 2)
                    return 1;

                result = pow(num1, num2);

                if (isnan(result) || isinf(result))
                    printf("Error! Invalid power operation.\n");
                else
                    printf("Result = %.2lf\n", result);
                break;

            case 7:
                printf("Enter a number: ");
                if (scanf("%lf", &num1) != 1)
                    return 1;

                if (num1 < 0)
                {
                    printf("Error! Negative number has no real square root.\n");
                }
                else
                {
                    result = sqrt(num1);
                    printf("Square Root = %.2lf\n", result);
                }
                break;

            case 8:
                printf("Enter total value and percentage: ");
                if (scanf("%lf %lf", &num1, &num2) != 2)
                    return 1;

                result = (num1 * num2) / 100;
                printf("%.2lf%% of %.2lf = %.2lf\n",
                       num2, num1, result);
                break;

            case 9:
                printf("Enter a non-negative integer (0-20): ");

                if (scanf("%d", &n) != 1)
                    return 1;

                if (n < 0 || n > 20)
                {
                    printf("Error! Enter a number between 0 and 20.\n");
                }
                else
                {
                    printf("%d! = %llu\n", n, factorial(n));
                }
                break;

            default:
                printf("Invalid choice! Please select 1-10.\n");
        }
    }

    return 0;
}