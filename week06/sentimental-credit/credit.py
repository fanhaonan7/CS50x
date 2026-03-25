import math
from cs50 import get_int
from collections import namedtuple

CreditInfo = namedtuple("CreditInfo", ["type", "firstN", "firstNinfo", "count"])
l_C = []
l_C.append(CreditInfo("VISA", 1, [4], [13, 16]))
l_C.append(CreditInfo("AMEX", 2, [34, 37], [15]))
l_C.append(CreditInfo("MASTERCARD", 2, [51, 52, 53, 54, 55], [16]))


def countDigits(n):
    return len(str(abs(n)))


def getFirstNDigits(n, r):
    count = countDigits(n)
    return n // (10 ** (count - r))


def getCreditType(credit):
    credit_type = "INVALID"
    # 位数
    n = countDigits(credit)
    if n < 2:
        return "INVALID"

    for i in range(len(l_C)):
        if getFirstNDigits(credit, l_C[i].firstN) in l_C[i].firstNinfo and n in l_C[i].count:
            credit_type = l_C[i].type
            break
    return credit_type


def creditIsValid(credit):
    i = 0
    sum = 0
    while credit != 0:
        i += 1
        a = credit % 10
        credit //= 10
        if i % 2 == 1:
            sum += a
        else:
            a *= 2
            sum += a // 10 + a % 10

    if sum % 10 == 0:
        return True
    else:
        return False


if __name__ == "__main__":
    # 获得credit number
    credit = get_int("Number: ")
    # 判断是哪种类型的卡
    credit_type = getCreditType(credit)

    if credit_type == "INVALID":
        print(credit_type)
    else:
        if not creditIsValid(credit):
            credit_type = "INVALID"
    print(credit_type)
