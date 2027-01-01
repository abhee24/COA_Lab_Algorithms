#include <stdio.h>
#include <stdlib.h>
#define SIZE 8
int A[SIZE] = {0};
int Q[SIZE] = {0};
int M[SIZE] = {0};
int temp[SIZE] = {0};
void binary(int n, int arr[])
{
    int i;
    for(i = 0; i < SIZE; i++)
    {
        arr[i] = n % 2;
        n /= 2;
    }
}
void display()
{
    int i;
    for(i = SIZE - 1; i >= 0; i--)
        printf("%d", A[i]);
    printf(" : ");
    for(i = SIZE - 1; i >= 0; i--)
        printf("%d", Q[i]);
}
void add()
{
    int i, carry = 0;
    for(i = 0; i < SIZE; i++)
    {
        temp[i] = A[i] + M[i] + carry;
        carry = temp[i] / 2;
        A[i] = temp[i] % 2;
    }
}
void subtract()
{
    int i, carry = 1;
    for(i = 0; i < SIZE; i++)
    {
        temp[i] = (1 - M[i]) + carry;
        carry = temp[i] / 2;
        temp[i] %= 2;
        temp[i] = A[i] + temp[i];
        A[i] = temp[i] % 2;
        carry = temp[i] / 2;
    }
}
void leftshift()
{
    int i;
    for(i = SIZE - 1; i > 0; i--)
        A[i] = A[i - 1];
    A[0] = Q[SIZE - 1];
    for(i = SIZE - 1; i > 0; i--)
        Q[i] = Q[i - 1];
    Q[0] = 0;
}
int main()
{
    int dividend, divisor;
    int i;
    printf("\tNON-RESTORING DIVISION ALGORITHM");
    printf("\nEnter Dividend: ");
    scanf("%d", &dividend);
    printf("Enter Divisor: ");
    scanf("%d", &divisor);
    if(divisor <= 0 || dividend < 0 || dividend > 127 || divisor > 127)
    {
        printf("Enter positive numbers within range 0 to 127.");
        return 0;
    }
    binary(dividend, Q);
    binary(divisor, M);
    printf("\n\nBinary Equivalents:");
    printf("\nDividend = ");
    for(i = SIZE - 1; i >= 0; i--)
        printf("%d", Q[i]);
    printf("\nDivisor  = ");
    for(i = SIZE - 1; i >= 0; i--)
        printf("%d", M[i]);
    printf("\n\nExpected Quotient = %d", dividend / divisor);
    printf("\nExpected Remainder = %d\n", dividend % divisor);
    for(i = 0; i < SIZE; i++)
    {
        printf("\n\n--> LEFT SHIFT: ");
        leftshift();
        display();
        if(A[SIZE - 1] == 0)
        {
            printf("\nSUBTRACT M: ");
            subtract();
        }
        else
        {
            printf("\nADD M: ");
            add();
        }
        display();
        if(A[SIZE - 1] == 0)
            Q[0] = 1;
        else
            Q[0] = 0;
        printf("\nUPDATE Q: ");
        display();
    }
    if(A[SIZE - 1] == 1)
    {
        printf("\n\nFINAL RESTORE: ");
        add();
        display();
    }
    printf("\n\nQuotient = ");
    for(i = SIZE - 1; i >= 0; i--)
        printf("%d", Q[i]);
    printf("\nRemainder = ");
    for(i = SIZE - 1; i >= 0; i--)
        printf("%d", A[i]);
    return 0;
}


