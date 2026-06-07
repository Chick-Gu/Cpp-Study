#include <iostream>

int main() {
    std::cout << "=== 算术运算符 ===" << std::endl;
    int a = 10, b = 3;
    std::cout << "a + b = " << (a + b) << std::endl;
    std::cout << "a - b = " << (a - b) << std::endl;
    std::cout << "a * b = " << (a * b) << std::endl;
    std::cout << "a / b = " << (a / b) << std::endl;
    std::cout << "a % b = " << (a % b) << std::endl;

    std::cout << "\n=== 自增自减 ===" << std::endl;
    int x = 5;
    std::cout << "x = " << x << std::endl;
    std::cout << "x++ = " << x++ << ", x = " << x << std::endl;
    std::cout << "++x = " << ++x << ", x = " << x << std::endl;
    std::cout << "x-- = " << x-- << ", x = " << x << std::endl;
    std::cout << "--x = " << --x << ", x = " << x << std::endl;

    std::cout << "\n=== 比较运算符 ===" << std::endl;
    std::cout << "a == b: " << (a == b) << std::endl;
    std::cout << "a != b: " << (a != b) << std::endl;
    std::cout << "a > b: " << (a > b) << std::endl;
    std::cout << "a < b: " << (a < b) << std::endl;
    std::cout << "a >= b: " << (a >= b) << std::endl;
    std::cout << "a <= b: " << (a <= b) << std::endl;

    std::cout << "\n=== 逻辑运算符 ===" << std::endl;
    bool p = true, q = false;
    std::cout << "p && q = " << (p && q) << std::endl;
    std::cout << "p || q = " << (p || q) << std::endl;
    std::cout << "!p = " << (!p) << std::endl;

    std::cout << "\n=== 位运算符 ===" << std::endl;
    int m = 5, n = 3;
    std::cout << "m = " << m << " (二进制: 101)" << std::endl;
    std::cout << "n = " << n << " (二进制: 011)" << std::endl;
    std::cout << "m & n = " << (m & n) << " (按位与)" << std::endl;
    std::cout << "m | n = " << (m | n) << " (按位或)" << std::endl;
    std::cout << "m ^ n = " << (m ^ n) << " (按位异或)" << std::endl;
    std::cout << "~m = " << (~m) << " (按位取反)" << std::endl;
    std::cout << "m << 1 = " << (m << 1) << " (左移)" << std::endl;
    std::cout << "m >> 1 = " << (m >> 1) << " (右移)" << std::endl;

    std::cout << "\n=== 赋值运算符 ===" << std::endl;
    int y = 10;
    y += 5;
    std::cout << "y += 5: " << y << std::endl;
    y -= 3;
    std::cout << "y -= 3: " << y << std::endl;
    y *= 2;
    std::cout << "y *= 2: " << y << std::endl;
    y /= 4;
    std::cout << "y /= 4: " << y << std::endl;
    y %= 3;
    std::cout << "y %= 3: " << y << std::endl;

    std::cout << "\n=== 三元运算符 ===" << std::endl;
    int num1 = 10, num2 = 20;
    int max = (num1 > num2) ? num1 : num2;
    std::cout << "max(" << num1 << ", " << num2 << ") = " << max << std::endl;

    std::cout << "\n=== sizeof运算符 ===" << std::endl;
    std::cout << "sizeof(int) = " << sizeof(int) << " 字节" << std::endl;
    std::cout << "sizeof(double) = " << sizeof(double) << " 字节" << std::endl;

    return 0;
}