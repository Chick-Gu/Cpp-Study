#include <iostream>
#include <string>
#include <vector>
#include <memory>

// ==================== 1. 浅拷贝 vs 深拷贝 ====================
class ShallowCopy {
private:
    int* data;
    int size;

public:
    ShallowCopy(int s) : size(s) {
        data = new int[size];
        for (int i = 0; i < size; i++) {
            data[i] = i * 10;
        }
        std::cout << "构造函数分配内存: " << size << std::endl;
    }

    // 浅拷贝构造函数（默认行为）
    ShallowCopy(const ShallowCopy& other) : size(other.size), data(other.data) {
        std::cout << "浅拷贝构造函数（危险！）" << std::endl;
        std::cout << "  指针地址: " << data << " (与原对象相同)" << std::endl;
    }

    ~ShallowCopy() {
        std::cout << "析构函数释放内存: " << size << std::endl;
        delete[] data;  // 会导致双重释放！
    }

    void display() const {
        std::cout << "数据: ";
        for (int i = 0; i < size && i < 5; i++) {
            std::cout << data[i] << " ";
        }
        std::cout << std::endl;
    }

    void modify(int index, int value) {
        if (index >= 0 && index < size) {
            data[index] = value;
        }
    }
};

class DeepCopy {
private:
    int* data;
    int size;

public:
    DeepCopy(int s) : size(s) {
        data = new int[size];
        for (int i = 0; i < size; i++) {
            data[i] = i * 10;
        }
        std::cout << "构造函数分配内存: " << size << std::endl;
    }

    // 深拷贝构造函数（正确实现）
    DeepCopy(const DeepCopy& other) : size(other.size) {
        data = new int[size];
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
        std::cout << "深拷贝构造函数（安全）" << std::endl;
        std::cout << "  指针地址: " << data << " (与原对象不同)" << std::endl;
    }

    // 拷贝赋值运算符
    DeepCopy& operator=(const DeepCopy& other) {
        if (this != &other) {
            delete[] data;  // 先释放原有内存
            size = other.size;
            data = new int[size];
            for (int i = 0; i < size; i++) {
                data[i] = other.data[i];
            }
            std::cout << "拷贝赋值运算符" << std::endl;
        }
        return *this;
    }

    ~DeepCopy() {
        std::cout << "析构函数释放内存: " << size << std::endl;
        delete[] data;
    }

    void display() const {
        std::cout << "数据: ";
        for (int i = 0; i < size && i < 5; i++) {
            std::cout << data[i] << " ";
        }
        std::cout << std::endl;
    }

    void modify(int index, int value) {
        if (index >= 0 && index < size) {
            data[index] = value;
        }
    }
};

// ==================== 2. 拷贝构造函数的调用时机 ====================
class CopyCallTime {
private:
    std::string name;

public:
    CopyCallTime(const std::string& n) : name(n) {
        std::cout << "构造: " << name << std::endl;
    }

    CopyCallTime(const CopyCallTime& other) : name(other.name) {
        std::cout << "拷贝构造: " << name << std::endl;
    }

    ~CopyCallTime() {
        std::cout << "析构: " << name << std::endl;
    }

    std::string getName() const { return name; }
};

void passByValue(CopyCallTime obj) {
    std::cout << "函数内: " << obj.getName() << std::endl;
}

CopyCallTime returnByValue() {
    CopyCallTime temp("临时对象");
    std::cout << "返回前: " << temp.getName() << std::endl;
    return temp;  // C++11起可能触发返回值优化(RVO)
}

// ==================== 3. 移动构造函数 ====================
class MoveDemo {
private:
    std::string* data;
    int size;

public:
    MoveDemo(int s) : size(s) {
        data = new std::string[size];
        for (int i = 0; i < size; i++) {
            data[i] = "item" + std::to_string(i);
        }
        std::cout << "构造函数: 大小=" << size << ", 地址=" << data << std::endl;
    }

    // 拷贝构造函数
    MoveDemo(const MoveDemo& other) : size(other.size) {
        data = new std::string[size];
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
        std::cout << "拷贝构造函数: 大小=" << size << std::endl;
    }

    // 移动构造函数
    MoveDemo(MoveDemo&& other) noexcept : size(other.size), data(other.data) {
        other.data = nullptr;
        other.size = 0;
        std::cout << "移动构造函数: 接管资源, 地址=" << data << std::endl;
    }

    // 移动赋值运算符
    MoveDemo& operator=(MoveDemo&& other) noexcept {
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

    ~MoveDemo() {
        if (data != nullptr) {
            std::cout << "析构函数: 释放地址=" << data << std::endl;
            delete[] data;
        } else {
            std::cout << "析构函数: 资源已移动，无资源可释放" << std::endl;
        }
    }

    void display() const {
        std::cout << "数据: ";
        for (int i = 0; i < size && i < 3; i++) {
            std::cout << data[i] << " ";
        }
        std::cout << std::endl;
    }

    bool isEmpty() const { return data == nullptr; }
};

// ==================== 4. 移动语义的应用场景 ====================
MoveDemo createMoveDemo() {
    return MoveDemo(5);  // 返回临时对象，触发移动构造
}

void processVector(std::vector<MoveDemo>& vec) {
    std::cout << "处理向量中的元素..." << std::endl;
    vec.push_back(MoveDemo(3));  // 移动到向量中
}

// ==================== 5. 禁用拷贝 ====================
class NonCopyable {
private:
    std::string name;
    int* data;

public:
    NonCopyable(const std::string& n) : name(n) {
        data = new int[100];
        std::cout << "构造: " << name << std::endl;
    }

    // 禁用拷贝构造函数
    NonCopyable(const NonCopyable&) = delete;

    // 禁用拷贝赋值运算符
    NonCopyable& operator=(const NonCopyable&) = delete;

    // 允许移动
    NonCopyable(NonCopyable&& other) noexcept : name(std::move(other.name)), data(other.data) {
        other.data = nullptr;
        std::cout << "移动构造: " << name << std::endl;
    }

    ~NonCopyable() {
        std::cout << "析构: " << name;
        if (data != nullptr) {
            std::cout << " (释放内存)" << std::endl;
            delete[] data;
        } else {
            std::cout << " (资源已移动)" << std::endl;
        }
    }
};

int main() {
    std::cout << "========== 1. 浅拷贝 vs 深拷贝 ==========" << std::endl;
    std::cout << "--- 浅拷贝（危险！）---" << std::endl;
    {
        ShallowCopy s1(5);
        std::cout << "s1: ";
        s1.display();

        ShallowCopy s2 = s1;  // 浅拷贝
        std::cout << "s2: ";
        s2.display();

        std::cout << "\n修改s2的第一个元素..." << std::endl;
        s2.modify(0, 999);

        std::cout << "s1: ";
        s1.display();  // 也会被修改！（浅拷贝的问题）
        std::cout << "s2: ";
        s2.display();
    }
    std::cout << "\n--- 深拷贝（安全）---" << std::endl;
    {
        DeepCopy d1(5);
        std::cout << "d1: ";
        d1.display();

        DeepCopy d2 = d1;  // 深拷贝
        std::cout << "d2: ";
        d2.display();

        std::cout << "\n修改d2的第一个元素..." << std::endl;
        d2.modify(0, 999);

        std::cout << "d1: ";
        d1.display();  // 不会被修改（深拷贝）
        std::cout << "d2: ";
        d2.display();
    }

    std::cout << "\n========== 2. 拷贝构造函数的调用时机 ==========" << std::endl;
    std::cout << "--- 以值传递参数 ---" << std::endl;
    {
        CopyCallTime obj("主对象");
        std::cout << "\n调用函数（以值传递）..." << std::endl;
        passByValue(obj);  // 会调用拷贝构造函数
        std::cout << "\n函数返回后..." << std::endl;
    }

    std::cout << "\n--- 返回值 ---" << std::endl;
    {
        auto result = returnByValue();  // 可能触发RVO/NRVO
        std::cout << "收到返回值: " << result.getName() << std::endl;
    }

    std::cout << "\n========== 3. 移动构造函数 ==========" << std::endl;
    std::cout << "--- 使用std::move ---" << std::endl;
    {
        MoveDemo m1(3);
        std::cout << "\n使用std::move移动构造m2..." << std::endl;
        MoveDemo m2 = std::move(m1);  // 移动构造
        std::cout << "m1是否为空: " << (m1.isEmpty() ? "是" : "否") << std::endl;
        std::cout << "m2: ";
        m2.display();
    }

    std::cout << "\n--- 从函数返回移动 ---" << std::endl;
    {
        MoveDemo m = createMoveDemo();
        std::cout << "收到移动的对象: ";
        m.display();
    }

    std::cout << "\n========== 4. 移动语义的应用场景 ==========" << std::endl;
    {
        std::vector<MoveDemo> vec;
        vec.reserve(3);  // 预分配空间
        processVector(vec);
        processVector(vec);
    }

    std::cout << "\n========== 5. 禁用拷贝 ==========" << std::endl;
    {
        NonCopyable nc1("对象1");
        // NonCopyable nc2 = nc1;  // 错误！拷贝被禁用
        NonCopyable nc3 = std::move(nc1);  // 正确！允许移动
    }

    return 0;
}
