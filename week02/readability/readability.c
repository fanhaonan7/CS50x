#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int lettersCount(string text);
int wordsCount(string text);
int sentencesCount(string text);

int main(void)
{
    // 获得文本
    string text = get_string("Text: ");

    // 计算字母、单词、句子个数
    // long letter = 0, word = 0, sentences = 0;
    int letters = lettersCount(text);
    int words = wordsCount(text);
    int sentences = sentencesCount(text);

    // 计算index
    float index = 0.0588 * letters / words * 100 - 0.296 * sentences / words * 100 - 15.8;
    // printf("lettes:%i words:%i sentences:%i\nindex:%f\n", letters, words, sentences, index);
    // 打印级别
    if (index < 1)
        printf("Before Grade 1\n");
    else if (index >= 16)
        printf("Grade 16+\n");
    else
        printf("Grade %i\n", (int) round(index));
}

int lettersCount(string text)
{
    int count = 0;
    for (int i = 0, n = strlen(text); i < n; i++)
    {
        char a = text[i];
        if (a >= 'a' && a <= 'z')
            count++;
        if (a >= 'A' && a <= 'Z')
            count++;
    }
    return count;
}

int wordsCount(string text)
{
    int count = 1;
    for (int i = 0, n = strlen(text); i < n; i++)
    {
        char a = text[i];
        if (a == ' ')
            count++;
    }
    return count;
}
int sentencesCount(string text)
{
    int count = 0;
    for (int i = 0, n = strlen(text); i < n; i++)
    {
        char a = text[i];
        if (a == '.' || a == '?' || a == '!')
            count++;
    }
    return count;
}
