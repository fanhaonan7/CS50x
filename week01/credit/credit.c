#include <cs50.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

string getCreditType(long credit);
int creditIsValid(long credit);
int countDigits(long n);
int getFirstNDigits(long n, int r);

int main(void)
{
    // 获得credit number
    long credit = get_long("Number: ");

    // 判断是哪种类型的卡
    string credit_type = getCreditType(credit);

    // 判断是否有效
    if (strcmp(credit_type, "INVALID") == 0)
    {
        printf("%s\n", credit_type);
        return 0;
    }
    else
    {
        if (!creditIsValid(credit))
            credit_type = "INVALID";
    }
    printf("%s\n", credit_type);
}

int countDigits(long n)
{
    int count = 0;

    if (n == 0)
        count = 1;

    while (n != 0)
    {
        n /= 10;
        count++;
    }
    return count;
}

int getFirstNDigits(long n, int r)
{
    // 位数
    int count = countDigits(n);
    return (int) (n / pow(10, count - r));
}

string getCreditType(long credit)
{
    string credit_type = "INVALID";
    // 位数
    int n = countDigits(credit);
    // 位数不能太少
    if (n < 2)
        return "INVALID";

    // 判断前两位
    // printf("%i\n", getFirstNDigits(credit, 2));
    switch (getFirstNDigits(credit, 1))
    {
        case 4:
            if (n == 13 || n == 16)
                credit_type = "VISA";
            break;
        case 3:
            switch (getFirstNDigits(credit, 2))
            {
                case 34:
                case 37:
                    if (n == 15)
                        credit_type = "AMEX";
                    break;
            }
            break;
        case 5:
            switch (getFirstNDigits(credit, 2))
            {
                case 51:
                case 52:
                case 53:
                case 54:
                case 55:
                    if (n == 16)
                        credit_type = "MASTERCARD";
                    break;
            }
            break;
    }

    return credit_type;
}

int creditIsValid(long credit)
{
    int i = 0;
    int sum = 0;
    while (credit != 0)
    {
        i++;
        int a = credit % 10;
        credit /= 10;
        if (i % 2 == 1)
        {
            sum += a;
            // printf("%i\n",a);
        }
        else
        {
            a *= 2;
            sum = sum + a / 10 + a % 10;
            // printf("%i %i\n", a / 10 , a % 10);
        }
    }
    // printf("sum:%i\n", sum);

    if (sum % 10 == 0)
        return 1;
    else
        return 0;
}
