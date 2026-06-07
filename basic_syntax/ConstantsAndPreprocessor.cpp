#include <iostream>
#include <string>

// ==================== 1. 常量定义 ====================
#define MAX_SIZE 100          // 宏定义常量
#define PI 3.14159           // 宏定义
#define AREA(r) (PI * r * r) // 带参数的宏

// const 常量（推荐方式）
const int MAX_WIDTH = 1920;
const int MAX_HEIGHT = 1080;
const std::string APP_NAME = "C++ Learning";
const double GRAVITY = 9.8;

// constexpr 常量（C++11，编译时常量）
constexpr int ARRAY_SIZE = 10;
constexpr double SPEED_OF_LIGHT = 299792458.0;

// 枚举常量
enum Color {
    RED = 1,
    GREEN = 2,
    BLUE = 4
};

// 枚举类（C++11，更安全）
enum class Priority {
    LOW = 1,
    MEDIUM,
    HIGH
};

int main() {
    std::cout << "========== 1. 常量定义 ==========" << std::endl;

    std::cout << "MAX_SIZE = " << MAX_SIZE << std::endl;
    std::cout << "PI = " << PI << std::endl;
    std::cout << "圆的面积(r=5) = " << AREA(5) << std::endl;

    std::cout << "\nconst常量: " << MAX_WIDTH << "x" << MAX_HEIGHT << std::endl;
    std::cout << "constexpr: ARRAY_SIZE = " << ARRAY_SIZE << std::endl;

    Color c = RED;
    std::cout << "枚举: RED = " << c << std::endl;

    Priority p = Priority::HIGH;
    std::cout << "枚举类: Priority::HIGH" << std::endl;

    std::cout << "\n========== 2. 类型别名 ==========" << std::endl;

    // typedef（C++98）
    typedef unsigned int uint_t;
    typedef std::string string_t;
    typedef int* int_ptr_t;

    // using（C++11，推荐方式）
    using uint = unsigned int;
    using String = std::string;
    using IntPtr = int*;
    using IntArray10 = int[10];

    uint age = 25;
    String name = "张三";
    IntPtr ptr = &age;

    std::cout << "年龄: " << age << std::endl;
    std::cout << "姓名: " << name << std::endl;
    std::cout << "指针地址: " << ptr << std::endl;

    std::cout << "\n========== 3. typedef与using高级用法 ==========" << std::endl;

    // 函数指针类型别名
    using Callback = void(*)(int, int);
    using BinaryOp = int(*)(int, int);

    // 复杂的类型别名
    using StringVector = std::vector<std::string>;
    using IntMatrix = int*[3];

    // using可以模板化（C++14）
    template<typename T>
    using Ptr = std::unique_ptr<T>;

    Ptr<int> smartPtr = std::make_unique<int>(42);
    std::cout << "智能指针值: " << *smartPtr << std::endl;

    std::cout << "\n========== 4. 预处理器的使用 ==========" << std::endl;

    // 条件编译
    #define DEBUG_MODE

    #ifdef DEBUG_MODE
        std::cout << "调试模式: 已开启" << std::endl;
    #else
        std::cout << "调试模式: 已关闭" << std::endl;
    #endif

    // 调试宏
    #define DEBUG(msg) std::cout << "[DEBUG] " << msg << std::endl
    #define INFO(msg) std::cout << "[INFO] " << msg << std::endl
    #define ERROR(msg) std::cout << "[ERROR] " << msg << std::endl

    DEBUG("这是一个调试信息");
    INFO("这是一个信息");
    ERROR("这是一个错误");

    // 字符串化
    #define TO_STRING(x) #x
    std::cout << "TO_STRING(hello) = " << TO_STRING(hello) << std::endl;
    std::cout << "TO_STRING(123) = " << TO_STRING(123) << std::endl;

    // 连接
    #define CONCAT(a, b) a ## b
    int xy = 100;
    std::cout << "CONCAT(x, y) = " << CONCAT(x, y) << std::endl;

    std::cout << "\n========== 5. 静态_assert（C++11） ==========" << std::endl;

    static_assert(sizeof(int) >= 4, "int类型至少需要4字节");
    static_assert(ARRAY_SIZE == 10, "数组大小必须为10");
    static_assert(sizeof(void*) >= 4, "指针至少4字节");

    std::cout << "所有静态断言通过" << std::endl;

    std::cout << "\n========== 6. auto与decltype ==========" << std::endl;

    // auto 自动类型推导
    auto a = 42;
    auto b = 3.14;
    auto c = "hello";
    auto d = std::string("world");

    std::cout << "auto a = " << a << " (类型推断)" << std::endl;
    std::cout << "auto b = " << b << " (类型推断)" << std::endl;
    std::cout << "auto c = " << c << " (类型推断)" << std::endl;

    // decltype 类型推导
    int x = 10;
    decltype(x) y = 20;  // y的类型与x相同

    const int& ref = x;
    decltype(ref) ref2 = x;  // ref2是const int&

    std::cout << "decltype(x) y = " << y << std::endl;

    // decltype在泛型编程中很有用
    std::cout << "\n========== 7. nullptr（C++11） ==========" << std::endl;

    int* ptr1 = nullptr;     // 推荐使用
    // int* ptr2 = NULL;     // 不推荐（可能与整数0混淆）
    // int* ptr3 = 0;       // 不推荐

    if (ptr1 == nullptr) {
        std::cout << "ptr1是空指针" << std::endl;
    }

    // nullptr的类型
    std::cout << "sizeof(nullptr) = " << sizeof(nullptr) << std::endl;

    std::cout << "\n========== 8. 类型转换 ==========" << std::endl;

    double pi = 3.14159;
    int intPi = static_cast<int>(pi);  // 截断
    std::cout << "static_cast: " << pi << " -> " << intPi << std::endl;

    // const_cast
    const int constVal = 100;
    int* nonConstPtr = const_cast<int*>(&constVal);
    *nonConstPtr = 200;  // 危险！修改const值

    // reinterpret_cast
    int num = 65;
    char* charPtr = reinterpret_cast<char*>(&num);
    std::cout << "reinterpret_cast: " << *charPtr << " (ASCII 65)" << std::endl;

    return 0;
}
