#include <iostream>
#include <string>

// ==================== 1. 基本概念 ====================
/*
 * 运算符重载允许重新定义C++运算符的行为，使其可以用于自定义类型。
 * 重载的运算符是具有特殊名称的函数：operator后跟运算符符号。
 *
 * 可以重载的运算符：
 * +  -  *  /  %  ^  &  |  ~  !  =  <  >
 * +=  -=  *=  /=  %=  ^=  &=  |=  <<  >>
 * <<= >>=  ==  !=  <=  >=  &&  ||  ++  --
 * ()  []  ->  ->*  new  new[]  delete  delete[]
 */

// ==================== 2. 算术运算符重载 ====================
class Point {
private:
    int x;
    int y;

public:
    Point(int x = 0, int y = 0) : x(x), y(y) {}

    // 重载加法运算符 (+)
    Point operator+(const Point& other) const {
        return Point(x + other.x, y + other.y);
    }

    // 重载减法运算符 (-)
    Point operator-(const Point& other) const {
        return Point(x - other.x, y - other.y);
    }

    // 重载一元负运算符 (-)
    Point operator-() const {
        return Point(-x, -y);
    }

    // 重载乘法运算符 (*)：标量乘法
    Point operator*(int scalar) const {
        return Point(x * scalar, y * scalar);
    }

    // 重载除法运算符 (/)
    Point operator/(int scalar) const {
        if (scalar == 0) {
            throw std::runtime_error("除数不能为零");
        }
        return Point(x / scalar, y / scalar);
    }

    void display() const {
        std::cout << "(" << x << ", " << y << ")";
    }
};

// ==================== 3. 友元函数实现运算符重载 ====================
class Complex {
private:
    double real;
    double imag;

public:
    Complex(double r = 0, double i = 0) : real(r), imag(i) {}

    // 友元函数声明
    friend Complex operator+(const Complex& c1, const Complex& c2);
    friend Complex operator-(const Complex& c1, const Complex& c2);
    friend Complex operator*(const Complex& c1, const Complex& c2);
    friend std::ostream& operator<<(std::ostream& os, const Complex& c);

    double getReal() const { return real; }
    double getImag() const { return imag; }
};

// 友元函数实现
Complex operator+(const Complex& c1, const Complex& c2) {
    return Complex(c1.real + c2.real, c1.imag + c2.imag);
}

Complex operator-(const Complex& c1, const Complex& c2) {
    return Complex(c1.real - c2.real, c1.imag - c2.imag);
}

Complex operator*(const Complex& c1, const Complex& c2) {
    // (a + bi) * (c + di) = (ac - bd) + (ad + bc)i
    return Complex(
        c1.real * c2.real - c1.imag * c2.imag,
        c1.real * c2.imag + c1.imag * c2.real
    );
}

std::ostream& operator<<(std::ostream& os, const Complex& c) {
    os << c.real;
    if (c.imag >= 0) {
        os << " + " << c.imag << "i";
    } else {
        os << " - " << -c.imag << "i";
    }
    return os;
}

// ==================== 4. 比较运算符重载 ====================
class Fraction {
private:
    int numerator;
    int denominator;

    // 求最大公约数
    int gcd(int a, int b) const {
        return b == 0 ? a : gcd(b, a % b);
    }

    // 化简分数
    void simplify() {
        int g = gcd(abs(numerator), abs(denominator));
        numerator /= g;
        denominator /= g;
        if (denominator < 0) {
            numerator = -numerator;
            denominator = -denominator;
        }
    }

public:
    Fraction(int n = 0, int d = 1) : numerator(n), denominator(d) {
        if (d == 0) {
            throw std::runtime_error("分母不能为零");
        }
        simplify();
    }

    // 重载相等运算符 (==)
    bool operator==(const Fraction& other) const {
        return numerator == other.numerator && denominator == other.denominator;
    }

    // 重载不等运算符 (!=)
    bool operator!=(const Fraction& other) const {
        return !(*this == other);
    }

    // 重载小于运算符 (<)
    bool operator<(const Fraction& other) const {
        return numerator * other.denominator < other.numerator * denominator;
    }

    // 重载大于运算符 (>)
    bool operator>(const Fraction& other) const {
        return other < *this;
    }

    // 重载小于等于运算符 (<=)
    bool operator<=(const Fraction& other) const {
        return !(other < *this);
    }

    // 重载大于等于运算符 (>=)
    bool operator>=(const Fraction& other) const {
        return !(*this < other);
    }

    void display() const {
        std::cout << numerator << "/" << denominator;
    }
};

// ==================== 5. 赋值运算符重载 ====================
class ArrayWrapper {
private:
    int* data;
    size_t size;

public:
    ArrayWrapper(size_t s) : size(s) {
        data = new int[size]();
        std::cout << "构造函数: 分配 " << size << " 个元素" << std::endl;
    }

    // 拷贝构造函数
    ArrayWrapper(const ArrayWrapper& other) : size(other.size) {
        data = new int[size];
        for (size_t i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
        std::cout << "拷贝构造函数" << std::endl;
    }

    // 移动构造函数
    ArrayWrapper(ArrayWrapper&& other) noexcept : size(other.size), data(other.data) {
        other.data = nullptr;
        other.size = 0;
        std::cout << "移动构造函数" << std::endl;
    }

    // 拷贝赋值运算符
    ArrayWrapper& operator=(const ArrayWrapper& other) {
        if (this != &other) {
            delete[] data;
            size = other.size;
            data = new int[size];
            for (size_t i = 0; i < size; i++) {
                data[i] = other.data[i];
            }
            std::cout << "拷贝赋值运算符" << std::endl;
        }
        return *this;
    }

    // 移动赋值运算符
    ArrayWrapper& operator=(ArrayWrapper&& other) noexcept {
        if (this != &other) {
            delete[] data;
            data = other.data;
            size = other.size;
            other.data = nullptr;
            other.size = 0;
            std::cout << "移动赋值运算符" << std::endl;
        }
        return *this;
    }

    ~ArrayWrapper() {
        if (data != nullptr) {
            std::cout << "析构函数: 释放 " << size << " 个元素" << std::endl;
            delete[] data;
        }
    }

    int& operator[](size_t index) {
        if (index >= size) {
            throw std::out_of_range("数组索引越界");
        }
        return data[index];
    }

    const int& operator[](size_t index) const {
        if (index >= size) {
            throw std::out_of_range("数组索引越界");
        }
        return data[index];
    }

    size_t getSize() const { return size; }
};

// ==================== 6. 下标运算符重载 ====================
class SafeArray {
private:
    int* data;
    size_t capacity;

public:
    SafeArray(size_t cap) : capacity(cap) {
        data = new int[capacity]();
    }

    ~SafeArray() {
        delete[] data;
    }

    int& operator[](size_t index) {
        if (index >= capacity) {
            throw std::out_of_range("索引超出范围: " + std::to_string(index));
        }
        return data[index];
    }

    const int& operator[](size_t index) const {
        if (index >= capacity) {
            throw std::out_of_range("索引超出范围: " + std::to_string(index));
        }
        return data[index];
    }
};

// ==================== 7. 函数调用运算符 (仿函数/lambda) ====================
class Adder {
private:
    int base;

public:
    Adder(int b) : base(b) {}

    int operator()(int x, int y) const {
        return x + y + base;
    }
};

class Multiplier {
private:
    int factor;

public:
    Multiplier(int f) : factor(f) {}

    int operator()(int x) const {
        return x * factor;
    }
};

// ==================== 8. 类型转换运算符 ====================
class SmartInt {
private:
    int value;

public:
    SmartInt(int v = 0) : value(v) {}

    // 转换为int
    explicit operator int() const {
        return value;
    }

    // 转换为double
    explicit operator double() const {
        return static_cast<double>(value);
    }

    // 转换为bool
    explicit operator bool() const {
        return value != 0;
    }

    SmartInt operator+(const SmartInt& other) const {
        return SmartInt(value + other.value);
    }

    void display() const {
        std::cout << "SmartInt: " << value << std::endl;
    }
};

int main() {
    std::cout << "========== 1. Point类算术运算符 ==========" << std::endl;
    Point p1(3, 4);
    Point p2(1, 2);

    std::cout << "p1 = ";
    p1.display();
    std::cout << std::endl;

    std::cout << "p2 = ";
    p2.display();
    std::cout << std::endl;

    Point p3 = p1 + p2;
    std::cout << "p1 + p2 = ";
    p3.display();
    std::cout << std::endl;

    Point p4 = p1 - p2;
    std::cout << "p1 - p2 = ";
    p4.display();
    std::cout << std::endl;

    Point p5 = -p1;
    std::cout << "-p1 = ";
    p5.display();
    std::cout << std::endl;

    Point p6 = p1 * 3;
    std::cout << "p1 * 3 = ";
    p6.display();
    std::cout << std::endl;

    std::cout << "\n========== 2. Complex类友元运算符 ==========" << std::endl;
    Complex c1(3, 4);
    Complex c2(1, 2);

    std::cout << "c1 = " << c1 << std::endl;
    std::cout << "c2 = " << c2 << std::endl;
    std::cout << "c1 + c2 = " << (c1 + c2) << std::endl;
    std::cout << "c1 - c2 = " << (c1 - c2) << std::endl;
    std::cout << "c1 * c2 = " << (c1 * c2) << std::endl;

    std::cout << "\n========== 3. Fraction类比较运算符 ==========" << std::endl;
    Fraction f1(1, 2);
    Fraction f2(2, 4);

    std::cout << "f1 = ";
    f1.display();
    std::cout << std::endl;

    std::cout << "f2 = ";
    f2.display();
    std::cout << std::endl;

    std::cout << "f1 == f2: " << (f1 == f2 ? "true" : "false") << std::endl;
    std::cout << "f1 < f2: " << (f1 < f2 ? "true" : "false") << std::endl;

    Fraction f3(3, 4);
    std::cout << "f3 = ";
    f3.display();
    std::cout << std::endl;
    std::cout << "f1 < f3: " << (f1 < f3 ? "true" : "false") << std::endl;

    std::cout << "\n========== 4. ArrayWrapper赋值运算符 ==========" << std::endl;
    {
        ArrayWrapper arr1(5);
        arr1[0] = 10;
        arr1[1] = 20;

        std::cout << "\n拷贝赋值..." << std::endl;
        ArrayWrapper arr2(3);
        arr2 = arr1;

        std::cout << "\n移动赋值..." << std::endl;
        ArrayWrapper arr3(2);
        arr3 = std::move(arr1);
    }

    std::cout << "\n========== 5. SafeArray下标运算符 ==========" << std::endl;
    SafeArray arr(5);
    for (int i = 0; i < 5; i++) {
        arr[i] = i * 10;
    }

    std::cout << "数组元素: ";
    for (int i = 0; i < 5; i++) {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;

    std::cout << "\n========== 6. 仿函数 (Function Object) ==========" << std::endl;
    Adder addFive(5);
    Multiplier mulThree(3);

    std::cout << "addFive(10, 20) = " << addFive(10, 20) << std::endl;
    std::cout << "mulThree(7) = " << mulThree(7) << std::endl;

    // STL算法中使用
    int numbers[] = {1, 2, 3, 4, 5};
    std::cout << "原数组: ";
    for (int n : numbers) std::cout << n << " ";
    std::cout << std::endl;

    std::cout << "乘以3后: ";
    for (int& n : numbers) {
        n = mulThree(n);
        std::cout << n << " ";
    }
    std::cout << std::endl;

    std::cout << "\n========== 7. 类型转换运算符 ==========" << std::endl;
    SmartInt si(42);

    int i = static_cast<int>(si);
    std::cout << "转换为int: " << i << std::endl;

    double d = static_cast<double>(si);
    std::cout << "转换为double: " << d << std::endl;

    bool b = static_cast<bool>(si);
    std::cout << "转换为bool: " << (b ? "true" : "false") << std::endl;

    return 0;
}
