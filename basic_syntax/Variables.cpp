#include <iostream>
#include <climits>

int main() {
    std::cout << "=== 变量与数据类型 ===" << std::endl;

    bool flag = true;
    char ch = 'A';
    wchar_t wch = L'中';
    short s = 32767;
    int i = 2147483647;
    long l = 2147483647L;
    long long ll = 9223372036854775807LL;
    float f = 3.14f;
    double d = 3.141592653589793;
    long double ld = 3.14159265358979323846L;

    std::cout << "bool: " << flag << std::endl;
    std::cout << "char: " << ch << std::endl;
    std::cout << "short: " << s << std::endl;
    std::cout << "int: " << i << std::endl;
    std::cout << "long: " << l << std::endl;
    std::cout << "long long: " << ll << std::endl;
    std::cout << "float: " << f << std::endl;
    std::cout << "double: " << d << std::endl;

    std::cout << "\n=== 类型大小 ===" << std::endl;
    std::cout << "bool: " << sizeof(bool) << " 字节" << std::endl;
    std::cout << "char: " << sizeof(char) << " 字节" << std::endl;
    std::cout << "short: " << sizeof(short) << " 字节" << std::endl;
    std::cout << "int: " << sizeof(int) << " 字节" << std::endl;
    std::cout << "long: " << sizeof(long) << " 字节" << std::endl;
    std::cout << "long long: " << sizeof(long long) << " 字节" << std::endl;
    std::cout << "float: " << sizeof(float) << " 字节" << std::endl;
    std::cout << "double: " << sizeof(double) << " 字节" << std::endl;

    std::cout << "\n=== 类型范围 ===" << std::endl;
    std::cout << "int 范围: " << INT_MIN << " ~ " << INT_MAX << std::endl;
    std::cout << "long long 范围: " << LLONG_MIN << " ~ " << LLONG_MAX << std::endl;

    return 0;
}