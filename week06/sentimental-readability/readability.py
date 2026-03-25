from cs50 import get_string


def lettersCount(text):
    count = 0
    for c in text:
        if 'a' <= c <= 'z' or 'A' <= c <= 'Z':
            count += 1
    return count


def wordsCount(text):
    return text.count(' ') + 1


def sentencesCount(text):
    return text.count('.') + text.count('?') + text.count('!')


def getIndex(letters, words, sentences):
    index = 0.0588 * letters / words * 100 - 0.296 * sentences / words * 100 - 15.8
    if index < 1:
        print("Before Grade 1")
    elif index >= 16:
        print("Grade 16+")
    else:
        print("Grade " + str(round(index)))


if __name__ == "__main__":
    # 获取文本
    text = get_string("Text: ")

    # 计算字母、单词、句子个数
    letters = lettersCount(text)
    words = wordsCount(text)
    sentences = sentencesCount(text)

    # 计算index
    getIndex(letters, words, sentences)
