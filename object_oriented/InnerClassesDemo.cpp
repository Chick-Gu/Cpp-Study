#include <iostream>
#include <string>
#include <functional>
#include <vector>

class Outer {
private:
    std::string name;
    int value;

public:
    Outer(const std::string& name, int value) : name(name), value(value) {}

    class Inner {
    private:
        Outer& outer;

    public:
        Inner(Outer& outer) : outer(outer) {}

        void display() const {
            std::cout << "内部类访问外部类: " << outer.name << ", value: " << outer.value << std::endl;
        }

        void modifyOuter(int newValue) {
            outer.value = newValue;
        }
    };

    static class StaticInner {
    public:
        static void display() {
            std::cout << "静态内部类" << std::endl;
        }

        void instanceMethod() {
            std::cout << "静态内部类的实例方法" << std::endl;
        }
    };

    void useInner() {
        Inner inner(*this);
        inner.display();
    }

    void useLambda() {
        std::cout << "\n=== Lambda表达式 (类似匿名类) ===" << std::endl;

        auto lambda = [this]() {
            std::cout << "Lambda访问外部类: " << name << ", value: " << value << std::endl;
        };

        lambda();

        auto lambdaWithCapture = [this](int increment) {
            value += increment;
            std::cout << "修改后value: " << value << std::endl;
        };

        lambdaWithCapture(10);
    }

    void useFunctionalInterface() {
        std::cout << "\n=== 函数式接口 (类似Java) ===" << std::endl;

        std::function<void()> callback = [this]() {
            std::cout << "回调函数执行: " << name << std::endl;
        };

        callback();

        std::function<int(int, int)> operation = [](int a, int b) {
            return a + b;
        };

        std::cout << "操作结果: " << operation(5, 3) << std::endl;
    }

    void useAnonymousClass() {
        std::cout << "\n=== 临时对象 (类似匿名类) ===" << std::endl;

        struct {
            void operator()(const std::string& msg) {
                std::cout << "匿名函数对象: " << msg << std::endl;
            }
        } anonymous;

        anonymous("Hello from anonymous object");
    }
};

int main() {
    std::cout << "=== 内部类演示 ===" << std::endl;

    Outer outer("外部类", 42);

    std::cout << "\n=== 成员内部类 ===" << std::endl;
    outer.useInner();

    Outer::Inner inner(outer);
    inner.display();
    inner.modifyOuter(100);

    std::cout << "\n=== 静态内部类 ===" << std::endl;
    Outer::StaticInner::display();

    Outer::StaticInner staticInner;
    staticInner.instanceMethod();

    std::cout << "\n=== Lambda表达式 ===" << std::endl;
    outer.useLambda();

    std::cout << "\n=== 函数式接口 ===" << std::endl;
    outer.useFunctionalInterface();

    std::cout << "\n=== 匿名类 ===" << std::endl;
    outer.useAnonymousClass();

    std::cout << "\n=== 高级Lambda用法 ===" << std::endl;

    auto lambda1 = []() { std::cout << "无参数Lambda" << std::endl; };
    lambda1();

    auto lambda2 = [](int x) { return x * 2; };
    std::cout << "Lambda2(5) = " << lambda2(5) << std::endl;

    int y = 10;
    auto lambda3 = [y](int x) { return x + y; };
    std::cout << "Lambda3(5) = " << lambda3(5) << std::endl;

    auto lambda4 = [&y](int x) { y += x; return y; };
    std::cout << "Lambda4(5) = " << lambda4(5) << ", y = " << y << std::endl;

    return 0;
}