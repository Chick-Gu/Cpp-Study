#include <iostream>
#include <memory>
#include <mutex>

class Singleton {
private:
    static std::unique_ptr<Singleton> instance;
    static std::mutex mutex;
    std::string data;

    Singleton() : data("单例数据") {
        std::cout << "Singleton构造" << std::endl;
    }

public:
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;

    static Singleton& getInstance() {
        std::lock_guard<std::mutex> lock(mutex);
        if (!instance) {
            instance = std::unique_ptr<Singleton>(new Singleton());
        }
        return *instance;
    }

    void doSomething() {
        std::cout << "执行单例操作: " << data << std::endl;
    }

    void setData(const std::string& newData) {
        data = newData;
    }

    std::string getData() const {
        return data;
    }
};

std::unique_ptr<Singleton> Singleton::instance = nullptr;
std::mutex Singleton::mutex;

class MeyerSingleton {
private:
    MeyerSingleton() {
        std::cout << "MeyerSingleton构造" << std::endl;
    }

public:
    MeyerSingleton(const MeyerSingleton&) = delete;
    MeyerSingleton& operator=(const MeyerSingleton&) = delete;

    static MeyerSingleton& getInstance() {
        static MeyerSingleton instance;
        return instance;
    }

    void doSomething() {
        std::cout << "Meyer单例操作" << std::endl;
    }
};

class EagerSingleton {
private:
    static EagerSingleton instance;
    std::string data;

    EagerSingleton() : data("饿汉单例数据") {
        std::cout << "EagerSingleton构造" << std::endl;
    }

public:
    EagerSingleton(const EagerSingleton&) = delete;
    EagerSingleton& operator=(const EagerSingleton&) = delete;

    static EagerSingleton& getInstance() {
        return instance;
    }

    void doSomething() {
        std::cout << "饿汉单例操作: " << data << std::endl;
    }
};

EagerSingleton EagerSingleton::instance;

int main() {
    std::cout << "=== 单例模式 ===" << std::endl;

    std::cout << "\n=== 懒汉单例 (线程安全) ===" << std::endl;
    Singleton& singleton1 = Singleton::getInstance();
    singleton1.doSomething();

    Singleton& singleton2 = Singleton::getInstance();
    singleton2.setData("修改后的数据");
    singleton2.doSomething();

    std::cout << "singleton1数据: " << singleton1.getData() << std::endl;
    std::cout << "singleton2数据: " << singleton2.getData() << std::endl;

    std::cout << "是否为同一实例: " << (&singleton1 == &singleton2 ? "是" : "否") << std::endl;

    std::cout << "\n=== Meyer单例 (推荐) ===" << std::endl;
    MeyerSingleton& meyer1 = MeyerSingleton::getInstance();
    meyer1.doSomething();

    MeyerSingleton& meyer2 = MeyerSingleton::getInstance();
    meyer2.doSomething();

    std::cout << "是否为同一实例: " << (&meyer1 == &meyer2 ? "是" : "否") << std::endl;

    std::cout << "\n=== 饿汉单例 ===" << std::endl;
    EagerSingleton& eager1 = EagerSingleton::getInstance();
    eager1.doSomething();

    EagerSingleton& eager2 = EagerSingleton::getInstance();
    eager2.doSomething();

    std::cout << "是否为同一实例: " << (&eager1 == &eager2 ? "是" : "否") << std::endl;

    std::cout << "\n=== 单例模式特点 ===" << std::endl;
    std::cout << "1. 保证一个类只有一个实例" << std::endl;
    std::cout << "2. 提供全局访问点" << std::endl;
    std::cout << "3. 懒汉模式：延迟初始化，需要考虑线程安全" << std::endl;
    std::cout << "4. 饿汉模式：程序启动时初始化，天然线程安全" << std::endl;
    std::cout << "5. Meyer单例：利用C++静态局部变量特性，简单高效" << std::endl;

    return 0;
}