#include <iostream>
#include <string>

int main() {
    std::cout << "=== 类型转换 ===" << std::endl;

    std::cout << "\n=== 隐式转换 (自动转换) ===" << std::endl;
    int i = 10;
    double d = i;
    std::cout << "int " << i << " -> double " << d << std::endl;

    float f = 3.14f;
    double d2 = f;
    std::cout << "float " << f << " -> double " << d2 << std::endl;

    char ch = 'A';
    int i2 = ch;
    std::cout << "char '" << ch << "' -> int " << i2 << std::endl;

    std::cout << "\n=== 显式转换 (强制转换) ===" << std::endl;
    double pi = 3.14159;
    int intPi = (int)pi;
    std::cout << "double " << pi << " -> int " << intPi << std::endl;

    double value = 10.8;
    int intValue = static_cast<int>(value);
    std::cout << "static_cast: " << value << " -> " << intValue << std::endl;

    std::cout << "\n=== C++风格转换运算符 ===" << std::endl;

    double num = 3.99;
    int truncated = static_cast<int>(num);
    std::cout << "static_cast<double->int>: " << num << " -> " << truncated << std::endl;

    const int constNum = 10;
    int& ref = const_cast<int&>(constNum);
    std::cout << "const_cast: " << ref << std::endl;

    int* ptr = &intValue;
    long* longPtr = reinterpret_cast<long*>(ptr);
    std::cout << "reinterpret_cast: 指针类型转换" << std::endl;

    class Base {
    public:
        virtual ~Base() {}
    };

    class Derived : public Base {};

    Base* basePtr = new Derived();
    Derived* derivedPtr = dynamic_cast<Derived*>(basePtr);
    if (derivedPtr) {
        std::cout << "dynamic_cast: 转换成功" << std::endl;
    }
    delete basePtr;

    std::cout << "\n=== 字符串转换 ===" << std::endl;
    std::string strNum = "123";
    int numFromString = std::stoi(strNum);
    std::cout << "string \"" << strNum << "\" -> int " << numFromString << std::endl;

    std::string strDouble = "3.14";
    double doubleFromString = std::stod(strDouble);
    std::cout << "string \"" << strDouble << "\" -> double " << doubleFromString << std::endl;

    int numToStr = 456;
    std::string stringFromNum = std::to_string(numToStr);
    std::cout << "int " << numToStr << " -> string \"" << stringFromNum << "\"" << std::endl;

    double doubleToStr = 3.14159;
    std::string stringFromDouble = std::to_string(doubleToStr);
    std::cout << "double " << doubleToStr << " -> string \"" << stringFromDouble << "\"" << std::endl;

    std::cout << "\n=== 数值转换函数 ===" << std::endl;
    std::string strInt = "42";
    int intVal = std::atoi(strInt.c_str());
    std::cout << "atoi: " << strInt << " -> " << intVal << std::endl;

    std::string strFloat = "3.14";
    float floatVal = std::atof(strFloat.c_str());
    std::cout << "atof: " << strFloat << " -> " << floatVal << std::endl;

    std::cout << "\n=== 检查转换安全性 ===" << std::endl;
    try {
        std::string invalid = "abc";
        int result = std::stoi(invalid);
    } catch (const std::invalid_argument& e) {
        std::cout << "转换失败: " << e.what() << std::endl;
    }

    try {
        std::string overflow = "999999999999999999999";
        long long result = std::stoll(overflow);
    } catch (const std::out_of_range& e) {
        std::cout << "数值溢出: " << e.what() << std::endl;
    }

    return 0;
}