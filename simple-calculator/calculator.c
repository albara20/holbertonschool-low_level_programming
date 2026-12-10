#include <stdio.h>

int main(void)
{
    int choice;
    double a, b;

    do
    {
        printf("Simple Calculator\n");
        printf("1) Add\n");
        printf("2) Subtract\n");
        printf("3) Multiply\n");
        printf("4) Divide\n");
        printf("0) Quit\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1)
            return (1);

        if (choice == 0)
            printf("Bye!\n");
        else if (choice < 0 || choice > 4)
            printf("Invalid choice\n");
        else if (choice == 1)
        {
          printf("A: ");
if (scanf("%lf", &a) != 1)
    return (1);

printf("B: ");
if (scanf("%lf", &b) != 1)
    return (1);
            printf("Result: %g\n", a + b);
        }
        else if (choice == 2)
        {
         printf("A: ");
if (scanf("%lf", &a) != 1)
    return (1);

printf("B: ");
if (scanf("%lf", &b) != 1)
    return (1);
            printf("Result: %g\n", a - b);
        }
        else if (choice == 3)
        {
           printf("A: ");
if (scanf("%lf", &a) != 1)
    return (1);

printf("B: ");
if (scanf("%lf", &b) != 1)
    return (1);
            printf("Result: %g\n", a * b);
        }
        else if (choice == 4)
        {
            printf("Enter two numbers: ");
            if (scanf("%lf %lf", &a, &b) != 2)
                return (1);

            if (b == 0)
                printf("Cannot divide by zero\n");
            else
                printf("Result: %g\n", a / b);
        }
        
    } while (choice != 0);

    return (0);
}
