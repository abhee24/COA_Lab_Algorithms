#include <stdio.h>
#include <stdlib.h>
#define SIZE 16
int num1, num2, carry;
int binaryA[SIZE] = {0};
int binaryB[SIZE] = {0};
int copyA[SIZE] = {0};
int compB[SIZE] = {0};
int product[SIZE] = {0};
int result[SIZE] = {0};
void binary()
{
    unsigned int x = (unsigned int)abs(num1);
    unsigned int y = (unsigned int)abs(num2);
    int i;
    for(i = 0; i < SIZE; i++)
    {
        binaryA[i] = x % 2;
        copyA[i] = binaryA[i];
        binaryB[i] = y % 2;
        x /= 2;
        y /= 2;
    }
    if(num1 < 0)
    {
        carry = 1;
        for(i = 0; i < SIZE; i++)
        {
            result[i] = (1 - binaryA[i]) + carry;
            carry = result[i] / 2;
            result[i] %= 2;
            binaryA[i] = result[i];
            copyA[i] = result[i];
        }
    }
    if(num2 < 0)
    {
        for(i = 0; i < SIZE; i++)
        {
            compB[i] = 1 - binaryB[i];
        }
        carry = 1;
        for(i = 0; i < SIZE; i++)
        {
            result[i] = compB[i] + carry;
            carry = result[i] / 2;
            result[i] %= 2;
            compB[i] = result[i];
        }
    }
    else
    {
        for(i = 0; i < SIZE; i++)
            compB[i] = 1 - binaryB[i];

        carry = 1;

        for(i = 0; i < SIZE; i++)
        {
            result[i] = compB[i] + carry;
            carry = result[i] / 2;
            result[i] %= 2;
            compB[i] = result[i];
        }
    }
}
void add(int number[])
{
    int i;
    carry = 0;
    for(i = 0; i < SIZE; i++)
    {
        result[i] = product[i] + number[i] + carry;
        carry = result[i] / 2;
        result[i] %= 2;
    }
    for(i = SIZE - 1; i >= 0; i--)
    {
        product[i] = result[i];
        printf("%d", product[i]);
    }
    printf(":");

    for(i = SIZE - 1; i >= 0; i--)
        printf("%d", copyA[i]);
}
void arshift()
{
    int temp = product[SIZE - 1];
    int temp2 = product[0];
    int i;
    for(i = 1; i < SIZE; i++)
        product[i - 1] = product[i];
    product[SIZE - 1] = temp;
    for(i = 1; i < SIZE; i++)
        copyA[i - 1] = copyA[i];
    copyA[SIZE - 1] = temp2;
    printf("\nAR-SHIFT: ");
    for(i = SIZE - 1; i >= 0; i--)
        printf("%d", product[i]);
    printf(":");
    for(i = SIZE - 1; i >= 0; i--)
        printf("%d", copyA[i]);
}
int main()
{
    int i, q = 0;
    printf("\tBOOTH'S MULTIPLICATION ALGORITHM");
    printf("\nEnter two numbers to multiply:");
    printf("\nEnter A: ");
    scanf("%d", &num1);
    printf("Enter B: ");
    scanf("%d", &num2);
    binary();
    printf("\n\nBinary Equivalents:");
    printf("\nA = ");
    for(i = SIZE - 1; i >= 0; i--)
        printf("%d", binaryA[i]);
    printf("\nB = ");
    for(i = SIZE - 1; i >= 0; i--)
        printf("%d", binaryB[i]);
    printf("\n\nExpected product = %lld",
           (long long)num1 * num2);
    printf("\n\n");
    for(i = 0; i < SIZE; i++)
    {
        int current = copyA[0];
        if(current == q)
        {
            printf("\n-->");
            arshift();
        }
        else if(current == 1 && q == 0)
        {
            printf("\n-->\nSUB B: ");
            add(compB);
            arshift();
        }
        else
        {
            printf("\n-->\nADD B: ");
            add(binaryB);
            arshift();
        }
        q = current;
    }
    printf("\n\nProduct is = ");
    for(i = SIZE - 1; i >= 0; i--)
        printf("%d", product[i]);
    for(i = SIZE - 1; i >= 0; i--)
        printf("%d", copyA[i]);
    return 0;
}

