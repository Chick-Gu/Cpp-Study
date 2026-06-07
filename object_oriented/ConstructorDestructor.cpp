#include <iostream>
#include <string>
#include <vector>

// ==================== 1. 默认构造函数 ====================
class DefaultConstructor {
private:
    int value;
    std::string name;

public:
    // 默认构造函数（无参数）
    DefaultConstructor() : value(0), name("unnamed") {
        std::cout << "默认构造函数调用" << std::endl;
    }

    void display() const {
        std::cout << name << ": " << value << std::endl;
    }
};

// ==================== 2. 参数化构造函数 ====================
class ParameterizedConstructor {
private:
    int id;
    std::string name;
    double score;

public:
    // 参数化构造函数
    ParameterizedConstructor(int id, const std::string& name, double score)
        : id(id), name(name), score(score) {
        std::cout << "参数化构造函数: " << name << std::endl;
    }

    void display() const {
        std::cout << "ID: " << id << ", 姓名: " << name << ", 分数: " << score << std::endl;
    }
};

// ==================== 3. 构造函数重载 ====================
class OverloadedConstructor {
private:
    int width;
    int height;
    std::string color;

public:
    // 默认构造函数
    OverloadedConstructor() : width(0), height(0), color("white") {
        std::cout << "构造函数1 (无参数)" << std::endl;
    }

    // 单参数构造函数
    explicit OverloadedConstructor(int size) : width(size), height(size), color("white") {
        std::cout << "构造函数2 (单参数): " << size << std::endl;
    }

    // 双参数构造函数
    OverloadedConstructor(int w, int h) : width(w), height(h), color("white") {
        std::cout << "构造函数3 (双参数): " << w << "x" << h << std::endl;
    }

    // 三参数构造函数
    OverloadedConstructor(int w, int h, const std::string& c)
        : width(w), height(h), color(c) {
        std::cout << "构造函数4 (三参数): " << w << "x" << h << ", 颜色: " << c << std::endl;
    }

    void display() const {
        std::cout << "宽: " << width << ", 高: " << height << ", 颜色: " << color << std::endl;
    }
};

// ==================== 4. 初始化列表 ====================
class InitListDemo {
private:
    int x;
    int y;
    int z;
    std::string name;
    std::vector<int> data;

public:
    // 使用初始化列表（推荐方式）
    InitListDemo(int x, int y, int z, const std::string& name, const std::vector<int>& data)
        : x(x), y(y), z(z), name(name), data(data) {
        std::cout << "使用初始化列表构造: " << name << std::endl;
    }

    void display() const {
        std::cout << name << ": (" << x << ", " << y << ", " << z << ")" << std::endl;
        std::cout << "数据: ";
        for (int v : data) {
            std::cout << v << " ";
        }
        std::cout << std::endl;
    }
};

// ==================== 5. 析构函数 ====================
class DestructorDemo {
private:
    std::string name;
    int* data;

public:
    DestructorDemo(const std::string& n, int size) : name(n) {
        data = new int[size];
        for (int i = 0; i < size; i++) {
            data[i] = i;
        }
        std::cout << "构造函数: " << name << ", 分配内存: " << size << "个整数" << std::endl;
    }

    ~DestructorDemo() {
        std::cout << "析构函数: " << name << ", 释放内存" << std::endl;
        delete[] data;
    }

    void display() const {
        std::cout << name << " 的数据: ";
        for (int i = 0; i < 3; i++) {
            std::cout << data[i] << " ";
        }
        std::cout << std::endl;
    }
};

// ==================== 6. 构造和析构顺序 ====================
class OrderDemo {
private:
    std::string name;
    static int counter;

public:
    OrderDemo(const std::string& n) : name(n) {
        counter++;
        std::cout << "构造 #" << counter << ": " << name << std::endl;
    }

    ~OrderDemo() {
        counter--;
        std::cout << "析构 #" << counter << ": " << name << std::endl;
    }
};

int OrderDemo::counter = 0;

// ==================== 7. 委托构造函数 (C++11) ====================
class DelegatingConstructor {
private:
    int x;
    int y;
    std::string label;

public:
    // 主构造函数（初始化所有成员）
    DelegatingConstructor(int x, int y, const std::string& label)
        : x(x), y(y), label(label) {
        std::cout << "主构造函数: (" << x << ", " << y << "), 标签: " << label << std::endl;
    }

    // 委托构造函数（委托给主构造函数）
    DelegatingConstructor(int x, int y) : DelegatingConstructor(x, y, "default") {
        std::cout << "委托构造: (" << x << ", " << y << ")" << std::endl;
    }

    // 委托构造函数（另一个委托）
    DelegatingConstructor() : DelegatingConstructor(0, 0) {
        std::cout << "委托构造 (无参数)" << std::endl;
    }

    void display() const {
        std::cout << "坐标: (" << x << ", " << y << "), 标签: " << label << std::endl;
    }
};

// ==================== 8. 构造函数的explicit关键字 ====================
class ExplicitDemo {
private:
    int value;

public:
    // explicit 防止隐式转换
    explicit ExplicitDemo(int v) : value(v) {
        std::cout << "explicit 构造函数: " << value << std::endl;
    }

    // 非 explicit 构造函数（可以隐式转换）
    ExplicitDemo(const char* str) : value(std::atoi(str)) {
        std::cout << "隐式构造函数: " << value << std::endl;
    }

    int getValue() const { return value; }
};

int main() {
    std::cout << "========== 1. 默认构造函数 ==========" << std::endl;
    DefaultConstructor dc;
    dc.display();

    std::cout << "\n========== 2. 参数化构造函数 ==========" << std::endl;
    ParameterizedConstructor pc(1001, "张三", 95.5);
    pc.display();

    std::cout << "\n========== 3. 构造函数重载 ==========" << std::endl;
    OverloadedConstructor oc1;           // 调用无参数构造函数
    OverloadedConstructor oc2(10);       // 调用单参数构造函数
    OverloadedConstructor oc3(20, 30);   // 调用双参数构造函数
    OverloadedConstructor oc4(40, 50, "red");  // 调用三参数构造函数

    std::cout << "\n========== 4. 初始化列表 ==========" << std::endl;
    std::vector<int> vec = {1, 2, 3, 4, 5};
    InitListDemo il(10, 20, 30, "点A", vec);
    il.display();

    std::cout << "\n========== 5. 析构函数 ==========" << std::endl;
    {
        DestructorDemo dd("对象1", 10);
        dd.display();
        std::cout << "对象即将离开作用域..." << std::endl;
    }
    std::cout << "对象已离开作用域，析构函数已调用" << std::endl;

    std::cout << "\n========== 6. 构造和析构顺序 ==========" << std::endl;
    {
        OrderDemo obj1("第一个");
        OrderDemo obj2("第二个");
        {
            OrderDemo obj3("第三个（内部）");
        }
        OrderDemo obj4("第四个");
    }

    std::cout << "\n========== 7. 委托构造函数 ==========" << std::endl;
    DelegatingConstructor dc1(5, 10, "自定义");
    DelegatingConstructor dc2(3, 7);
    DelegatingConstructor dc3;

    std::cout << "\n========== 8. explicit关键字 ==========" << std::endl;
    // ExplicitDemo e1 = 10;  // 错误！explicit 防止隐式转换
    ExplicitDemo e2(10);      // 正确：显式构造
    ExplicitDemo e3 = "42";   // 正确：char* 可以隐式转换
    std::cout << "e2 = " << e2.getValue() << ", e3 = " << e3.getValue() << std::endl;

    return 0;
}
