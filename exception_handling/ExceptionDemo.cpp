#include <iostream>
#include <stdexcept>
#include <vector>
#include <memory>

int main() {
    std::cout << "=== 异常处理 ===" << std::endl;

    std::cout << "\n=== 基本异常处理 ===" << std::endl;
    try {
        int divisor = 0;
        if (divisor == 0) {
            throw std::runtime_error("除数不能为零");
        }
        int result = 10 / divisor;
        std::cout << "结果: " << result << std::endl;
    } catch (const std::runtime_error& e) {
        std::cout << "捕获异常: " << e.what() << std::endl;
    }

    std::cout << "\n=== 多种异常类型 ===" << std::endl;
    try {
        std::vector<int> vec = {1, 2, 3};
        int index = 5;

        if (index < 0) {
            throw std::invalid_argument("索引不能为负数");
        }

        if (index >= vec.size()) {
            throw std::out_of_range("索引超出范围");
        }

        std::cout << "元素: " << vec[index] << std::endl;

    } catch (const std::invalid_argument& e) {
        std::cout << "无效参数异常: " << e.what() << std::endl;
    } catch (const std::out_of_range& e) {
        std::cout << "越界异常: " << e.what() << std::endl;
    } catch (const std::exception& e) {
        std::cout << "其他异常: " << e.what() << std::endl;
    }

    std::cout << "\n=== 标准异常类型 ===" << std::endl;
    std::vector<std::exception*> exceptions;

    exceptions.push_back(new std::invalid_argument("无效参数"));
    exceptions.push_back(new std::out_of_range("越界"));
    exceptions.push_back(new std::runtime_error("运行时错误"));
    exceptions.push_back(new std::logic_error("逻辑错误"));

    for (auto* ex : exceptions) {
        try {
            throw *ex;
        } catch (const std::exception& e) {
            std::cout << "异常类型: " << typeid(e).name() << ", 消息: " << e.what() << std::endl;
        }
        delete ex;
    }

    std::cout << "\n=== 自定义异常 ===" << std::endl;

    class InvalidAgeException : public std::exception {
    private:
        std::string message;

    public:
        InvalidAgeException(const std::string& msg) : message(msg) {}

        const char* what() const noexcept override {
            return message.c_str();
        }
    };

    auto validateAge = [](int age) {
        if (age < 0) {
            throw InvalidAgeException("年龄不能为负数");
        }
        if (age > 150) {
            throw InvalidAgeException("年龄不能超过150岁");
        }
        std::cout << "年龄验证通过: " << age << "岁" << std::endl;
    };

    try {
        validateAge(25);
        validateAge(-5);
    } catch (const InvalidAgeException& e) {
        std::cout << "自定义异常: " << e.what() << std::endl;
    }

    std::cout << "\n=== 异常传播 ===" << std::endl;

    void functionA() {
        std::cout << "函数A开始" << std::endl;
        throw std::runtime_error("函数A抛出异常");
    }

    void functionB() {
        std::cout << "函数B开始" << std::endl;
        functionA();
        std::cout << "函数B结束" << std::endl;
    }

    void functionC() {
        std::cout << "函数C开始" << std::endl;
        try {
            functionB();
        } catch (const std::exception& e) {
            std::cout << "函数C捕获异常: " << e.what() << std::endl;
            throw;
        }
    }

    try {
        functionC();
    } catch (const std::exception& e) {
        std::cout << "主函数捕获异常: " << e.what() << std::endl;
    }

    std::cout << "\n=== RAII资源管理 ===" << std::endl;

    class Resource {
    private:
        std::string name;

    public:
        Resource(const std::string& name) : name(name) {
            std::cout << "资源 " << name << " 已分配" << std::endl;
        }

        ~Resource() {
            std::cout << "资源 " << name << " 已释放" << std::endl;
        }

        void use() {
            std::cout << "使用资源 " << name << std::endl;
        }
    };

    try {
        Resource res("文件资源");
        res.use();
        throw std::runtime_error("发生异常");
    } catch (const std::exception& e) {
        std::cout << "异常处理: " << e.what() << std::endl;
    }

    std::cout << "\n=== 智能指针异常安全 ===" << std::endl;

    auto processData = []() {
        auto data = std::make_unique<int[]>(100);
        data[0] = 42;

        if (data[0] > 100) {
            throw std::runtime_error("数据异常");
        }

        return data[0];
    };

    try {
        int result = processData();
        std::cout << "处理结果: " << result << std::endl;
    } catch (const std::exception& e) {
        std::cout << "处理异常: " << e.what() << std::endl;
    }

    std::cout << "\n=== noexcept说明符 ===" << std::endl;

    void noThrowFunction() noexcept {
        std::cout << "这个函数保证不抛出异常" << std::endl;
    }

    void conditionalNoThrow(bool throwException) noexcept(false) {
        if (throwException) {
            throw std::runtime_error("可能抛出异常");
        }
    }

    noThrowFunction();

    try {
        conditionalNoThrow(true);
    } catch (const std::exception& e) {
        std::cout << "捕获异常: " << e.what() << std::endl;
    }

    return 0;
}