#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

void conversion(string s, string key);

int main(int argc, string argv[])
{
    // 参数个数为一个
    if (argc != 2)
    {
        printf("Usage: ./substitution key\n");
        return 1;
    }
    string key = argv[1];

    // key的长度为26
    if (strlen(key) != 26)
    {
        printf("Key must contain 26 characters.\n");
        return 1;
    }

    // 不能有除字母外的其他字符，且不能有重复
    int count[26] = {0};
    for (int i = 0, n = strlen(key); i < n; i++)
    {
        char c = tolower(key[i]);
        if (!isalpha(c))
        {
            printf("Key must only contain alphabetic characters.\n");
            return 1;
        }
        if (count[c - 'a'] == 1)
        {
            printf("Key must not contain repeated characters.\n");
            return 1;
        }
        count[c - 'a'] = 1;
    }

    // 获得输入
    string s = get_string("plaintext:  ");
    printf("ciphertext: ");
    conversion(s, key);
}

void conversion(string s, string key)
{
    for (int i = 0, n = strlen(s); i < n; i++)
    {
        char c = s[i], mapped = 'a';
        if (!isalpha(c))
            mapped = c;
        else
        {
            mapped = key[tolower(c) - 'a'];
            if (isupper(c))
                mapped = toupper(mapped);
            else
                mapped = tolower(mapped);
        }
        printf("%c", mapped);
    }
    printf("\n");
}
