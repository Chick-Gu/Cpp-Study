#include <iostream>
#include <string>
#include <vector>
#include <functional>

// ==================== 1. 函数基础 ====================
int add(int a, int b) {
    return a + b;
}

// 默认参数
void printMessage(const std::string& msg = "Hello") {
    std::cout << msg << std::endl;
}

// 内联函数
inline int square(int x) {
    return x * x;
}

// ==================== 2. 函数重载 ====================
int max(int a, int b) {
    return (a > b) ? a : b;
}

double max(double a, double b) {
    return (a > b) ? a : b;
}

std::string max(const std::string& a, const std::string& b) {
    return (a.length() > b.length()) ? a : b;
}

// ==================== 3. 函数指针 ====================
int multiply(int a, int b) {
    return a * b;
}

int divide(int a, int b) {
    if (b != 0) return a / b;
    return 0;
}

// ==================== 4. 引用 ====================
void swap(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

int& getElement(std::vector<int>& vec, size_t index) {
    return vec[index];
}

// ==================== 5. 指针基础 ====================
void pointerDemo() {
    int value = 42;
    int* ptr = &value;

    std::cout << "值: " << value << std::endl;
    std::cout << "地址: " << &value << std::endl;
    std::cout << "指针值: " << ptr << std::endl;
    std::cout << "解引用: " << *ptr << std::endl;

    // 指针运算
    int arr[] = {10, 20, 30, 40, 50};
    int* pArr = arr;

    std::cout << "\n指针运算:" << std::endl;
    std::cout << "pArr[0] = " << pArr[0] << std::endl;
    std::cout << "*(pArr+1) = " << *(pArr + 1) << std::endl;
    std::cout << "pArr[3] = " << pArr[3] << std::endl;
}

// ==================== 6. 智能指针 ====================
#include <memory>

void smartPointerDemo() {
    // unique_ptr - 独占所有权
    std::unique_ptr<int> up1 = std::make_unique<int>(100);
    std::cout << "unique_ptr值: " << *up1 << std::endl;

    // 移动unique_ptr
    std::unique_ptr<int> up2 = std::move(up1);
    if (!up1) {
        std::cout << "up1已转移所有权" << std::endl;
    }
    std::cout << "up2值: " << *up2 << std::endl;

    // shared_ptr - 共享所有权
    std::shared_ptr<int> sp1 = std::make_shared<int>(200);
    std::shared_ptr<int> sp2 = sp1;
    std::cout << "\nshared_ptr值: " << *sp1 << std::endl;
    std::cout << "引用计数: " << sp1.use_count() << std::endl;
}

// ==================== 7. lambda与std::function ====================
void lambdaDemo() {
    // 基本lambda
    auto add = [](int a, int b) { return a + b; };
    std::cout << "lambda add: " << add(3, 4) << std::endl;

    // std::function包装器
    std::function<int(int, int)> func = add;
    std::cout << "function包装: " << func(5, 6) << std::endl;

    // 使用function实现回调
    std::vector<std::function<void(int)>> callbacks;

    callbacks.push_back([](int x) { std::cout << "回调1: " << x * 2 << std::endl; });
    callbacks.push_back([](int x) { std::cout << "回调2: " << x * 3 << std::endl; });

    for (auto& cb : callbacks) {
        cb(10);
    }
}

// ==================== 8. 可变参数模板 ====================
template<typename T>
T sum(T value) {
    return value;
}

template<typename T, typename... Args>
T sum(T first, Args... args) {
    return first + sum(args...);
}

// ==================== 9. 递归模板 ====================
template<size_t N>
struct Fibonacci {
    static const size_t value = Fibonacci<N-1>::value + Fibonacci<N-2>::value;
};

template<>
struct Fibonacci<0> {
    static const size_t value = 0;
};

template<>
struct Fibonacci<1> {
    static const size_t value = 1;
};

// ==================== 10. 递归函数 ====================
int factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

int fibonacci(int n) {
    if (n <= 1) return n;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

int main() {
    std::cout << "========== 1. 函数基础 ==========" << std::endl;
    std::cout << "add(3, 5) = " << add(3, 5) << std::endl;
    printMessage();
    printMessage("自定义消息");
    std::cout << "square(7) = " << square(7) << std::endl;

    std::cout << "\n========== 2. 函数重载 ==========" << std::endl;
    std::cout << "max(3, 5) = " << max(3, 5) << std::endl;
    std::cout << "max(3.14, 2.71) = " << max(3.14, 2.71) << std::endl;
    std::cout << "max(hello, world) = " << max(std::string("hello"), std::string("world")) << std::endl;

    std::cout << "\n========== 3. 函数指针 ==========" << std::endl;
    int (*operation)(int, int);

    operation = multiply;
    std::cout << "multiply(4, 5) = " << operation(4, 5) << std::endl;

    operation = divide;
    std::cout << "divide(20, 4) = " << operation(20, 4) << std::endl;

    // 函数指针数组
    int (*ops[])(int, int) = {add, multiply, divide};
    std::cout << "调用函数指针数组:" << std::endl;
    for (auto op : ops) {
        std::cout << "  结果: " << op(10, 5) << std::endl;
    }

    std::cout << "\n========== 4. 引用 ==========" << std::endl;
    int x = 10, y = 20;
    std::cout << "交换前: x=" << x << ", y=" << y << std::endl;
    swap(x, y);
    std::cout << "交换后: x=" << x << ", y=" << y << std::endl;

    std::vector<int> vec = {1, 2, 3, 4, 5};
    getElement(vec, 2) = 100;  // 修改元素
    std::cout << "修改vec[2]后: ";
    for (int v : vec) std::cout << v << " ";
    std::cout << std::endl;

    std::cout << "\n========== 5. 指针 ==========" << std::endl;
    pointerDemo();

    std::cout << "\n========== 6. 智能指针 ==========" << std::endl;
    smartPointerDemo();

    std::cout << "\n========== 7. Lambda与Function ==========" << std::endl;
    lambdaDemo();

    std::cout << "\n========== 8. 可变参数模板 ==========" << std::endl;
    std::cout << "sum(1, 2, 3, 4, 5) = " << sum(1, 2, 3, 4, 5) << std::endl;
    std::cout << "sum(1.5, 2.5, 3.5) = " << sum(1.5, 2.5, 3.5) << std::endl;

    std::cout << "\n========== 9. 递归模板 ==========" << std::endl;
    std::cout << "Fibonacci<10> = " << Fibonacci<10>::value << std::endl;
    std::cout << "Fibonacci<20> = " << Fibonacci<20>::value << std::endl;

    std::cout << "\n========== 10. 递归函数 ==========" << std::endl;
    std::cout << "factorial(5) = " << factorial(5) << std::endl;
    std::cout << "fibonacci(10) = " << fibonacci(10) << std::endl;

    return 0;
}
