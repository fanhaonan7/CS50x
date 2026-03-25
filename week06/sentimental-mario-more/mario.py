from cs50 import get_int


def get_input():
    height = get_int("Height: ")
    while height < 1 or height > 8:
        height = get_input()
    return height


def print_pyramid(height):
    for i in range(1, height + 1):
        print(' ' * (height - i) + '#' * i + '  ' + '#' * i)


if __name__ == "__main__":
    print_pyramid(get_input())
