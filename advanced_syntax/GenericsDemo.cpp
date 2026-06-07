#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

template<typename T>
class Box {
private:
    T content;

public:
    Box(const T& value) : content(value) {}

    T get() const {
        return content;
    }

    void set(const T& value) {
        content = value;
    }

    void display() const {
        std::cout << "Box内容: " << content << std::endl;
    }
};

template<typename T>
T add(T a, T b) {
    return a + b;
}

template<typename T>
T findMax(const std::vector<T>& vec) {
    if (vec.empty()) {
        throw std::runtime_error("向量为空");
    }

    T maxVal = vec[0];
    for (const auto& item : vec) {
        if (item > maxVal) {
            maxVal = item;
        }
    }
    return maxVal;
}

template<typename T>
void printVector(const std::vector<T>& vec) {
    for (const auto& item : vec) {
        std::cout << item << " ";
    }
    std::cout << std::endl;
}

template<typename T, int SIZE>
class FixedArray {
private:
    T data[SIZE];

public:
    FixedArray() {
        for (int i = 0; i < SIZE; i++) {
            data[i] = T();
        }
    }

    T& operator[](int index) {
        if (index < 0 || index >= SIZE) {
            throw std::out_of_range("索引超出范围");
        }
        return data[index];
    }

    const T& operator[](int index) const {
        if (index < 0 || index >= SIZE) {
            throw std::out_of_range("索引超出范围");
        }
        return data[index];
    }

    int size() const {
        return SIZE;
    }

    void fill(const T& value) {
        for (int i = 0; i < SIZE; i++) {
            data[i] = value;
        }
    }

    void display() const {
        for (int i = 0; i < SIZE; i++) {
            std::cout << data[i] << " ";
        }
        std::cout << std::endl;
    }
};

template<typename T>
class Stack {
private:
    std::vector<T> elements;

public:
    void push(const T& element) {
        elements.push_back(element);
    }

    T pop() {
        if (elements.empty()) {
            throw std::runtime_error("栈为空");
        }
        T top = elements.back();
        elements.pop_back();
        return top;
    }

    T& top() {
        if (elements.empty()) {
            throw std::runtime_error("栈为空");
        }
        return elements.back();
    }

    bool empty() const {
        return elements.empty();
    }

    size_t size() const {
        return elements.size();
    }
};

template<typename T>
typename std::enable_if<std::is_integral<T>::value, T>::type
doubleValue(T value) {
    return value * 2;
}

template<typename T>
typename std::enable_if<std::is_floating_point<T>::value, T>::type
doubleValue(T value) {
    return value * 2.0;
}

template<typename T>
void processValue(T value) {
    std::cout << "处理值: " << value << ", 类型: " << typeid(T).name() << std::endl;
}

template<>
void processValue<std::string>(std::string value) {
    std::cout << "处理字符串: " << value << ", 长度: " << value.length() << std::endl;
}

int main() {
    std::cout << "=== 泛型编程 ===" << std::endl;

    std::cout << "\n=== 泛型类 ===" << std::endl;
    Box<int> intBox(42);
    intBox.display();

    Box<double> doubleBox(3.14);
    doubleBox.display();

    Box<std::string> stringBox("Hello C++");
    stringBox.display();

    std::cout << "\n=== 泛型函数 ===" << std::endl;
    std::cout << "add(5, 3) = " << add(5, 3) << std::endl;
    std::cout << "add(3.14, 2.86) = " << add(3.14, 2.86) << std::endl;
    std::cout << "add(std::string(\"Hello, \"), std::string(\"World\")) = "
              << add(std::string("Hello, "), std::string("World")) << std::endl;

    std::cout << "\n=== 泛型算法 ===" << std::endl;
    std::vector<int> intVec = {1, 5, 3, 9, 2, 8, 4, 7, 6};
    std::cout << "整数向量: ";
    printVector(intVec);
    std::cout << "最大值: " << findMax(intVec) << std::endl;

    std::vector<double> doubleVec = {1.1, 5.5, 3.3, 9.9, 2.2};
    std::cout << "双精度向量: ";
    printVector(doubleVec);
    std::cout << "最大值: " << findMax(doubleVec) << std::endl;

    std::cout << "\n=== 非类型模板参数 ===" << std::endl;
    FixedArray<int, 5> intArray;
    intArray[0] = 10;
    intArray[1] = 20;
    intArray[2] = 30;
    std::cout << "固定大小数组: ";
    intArray.display();

    FixedArray<double, 3> doubleArray;
    doubleArray.fill(3.14);
    std::cout << "填充后的数组: ";
    doubleArray.display();

    std::cout << "\n=== 泛型容器 ===" << std::endl;
    Stack<int> intStack;
    intStack.push(1);
    intStack.push(2);
    intStack.push(3);

    std::cout << "栈大小: " << intStack.size() << std::endl;
    std::cout << "栈顶元素: " << intStack.top() << std::endl;

    while (!intStack.empty()) {
        std::cout << "弹出: " << intStack.pop() << std::endl;
    }

    Stack<std::string> stringStack;
    stringStack.push("First");
    stringStack.push("Second");
    stringStack.push("Third");

    std::cout << "字符串栈大小: " << stringStack.size() << std::endl;
    while (!stringStack.empty()) {
        std::cout << "弹出: " << stringStack.pop() << std::endl;
    }

    std::cout << "\n=== 类型特征 (SFINAE) ===" << std::endl;
    std::cout << "doubleValue(5) = " << doubleValue(5) << std::endl;
    std::cout << "doubleValue(3.14) = " << doubleValue(3.14) << std::endl;

    std::cout << "\n=== 模板特化 ===" << std::endl;
    processValue(42);
    processValue(3.14);
    processValue<std::string>("Hello World");

    std::cout << "\n=== 可变参数模板 (C++11) ===" << std::endl;
    auto printAll = [](auto... args) {
        (std::cout << ... << args) << std::endl;
    };

    printAll("Hello", " ", "World", "!", " ", 2024);
    printAll("数字: ", 1, 2, 3, 4, 5);

    std::cout << "\n=== 模板元编程 ===" << std::endl;
    template<int N>
    struct Factorial {
        static constexpr int value = N * Factorial<N - 1>::value;
    };

    template<>
    struct Factorial<0> {
        static constexpr int value = 1;
    };

    std::cout << "Factorial<5>::value = " << Factorial<5>::value << std::endl;
    std::cout << "Factorial<10>::value = " << Factorial<10>::value << std::endl;

    return 0;
}