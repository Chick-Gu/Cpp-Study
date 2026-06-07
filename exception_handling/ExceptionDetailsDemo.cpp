#include <iostream>
#include <fstream>
#include <stdexcept>
#include <memory>
#include <vector>

class DatabaseConnection {
private:
    std::string connectionString;
    bool connected;

public:
    DatabaseConnection(const std::string& connStr) : connectionString(connStr), connected(false) {
        std::cout << "创建数据库连接: " << connectionString << std::endl;
    }

    void connect() {
        if (connectionString.empty()) {
            throw std::invalid_argument("连接字符串不能为空");
        }
        connected = true;
        std::cout << "数据库连接成功" << std::endl;
    }

    void disconnect() {
        if (connected) {
            connected = false;
            std::cout << "数据库连接关闭" << std::endl;
        }
    }

    ~DatabaseConnection() {
        disconnect();
    }

    void query(const std::string& sql) {
        if (!connected) {
            throw std::runtime_error("数据库未连接");
        }
        std::cout << "执行查询: " << sql << std::endl;
    }
};

class FileReader {
private:
    std::string filename;

public:
    FileReader(const std::string& file) : filename(file) {
        std::cout << "创建文件读取器: " << filename << std::endl;
    }

    std::vector<std::string> readLines() {
        std::ifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("无法打开文件: " + filename);
        }

        std::vector<std::string> lines;
        std::string line;
        while (std::getline(file, line)) {
            lines.push_back(line);
        }

        file.close();
        return lines;
    }
};

class BusinessException : public std::exception {
private:
    std::string message;
    int errorCode;

public:
    BusinessException(const std::string& msg, int code) : message(msg), errorCode(code) {}

    const char* what() const noexcept override {
        return message.c_str();
    }

    int getErrorCode() const { return errorCode; }
};

class ValidationException : public std::exception {
private:
    std::string fieldName;
    std::string errorMessage;

public:
    ValidationException(const std::string& field, const std::string& msg)
        : fieldName(field), errorMessage(msg) {}

    const char* what() const noexcept override {
        return (fieldName + ": " + errorMessage).c_str();
    }

    std::string getFieldName() const { return fieldName; }
};

void validateUserData(const std::string& name, int age, const std::string& email) {
    if (name.empty()) {
        throw ValidationException("name", "姓名不能为空");
    }
    if (name.length() < 2) {
        throw ValidationException("name", "姓名长度不能少于2个字符");
    }
    if (age < 0) {
        throw ValidationException("age", "年龄不能为负数");
    }
    if (age > 150) {
        throw ValidationException("age", "年龄不能超过150岁");
    }
    if (email.empty()) {
        throw ValidationException("email", "邮箱不能为空");
    }
    if (email.find('@') == std::string::npos) {
        throw ValidationException("email", "邮箱格式不正确");
    }
}

void processBusinessLogic(const std::string& operation) {
    if (operation == "invalid") {
        throw BusinessException("无效的业务操作", 400);
    }
    if (operation == "unauthorized") {
        throw BusinessException("未授权访问", 401);
    }
    if (operation == "not_found") {
        throw BusinessException("资源未找到", 404);
    }
    std::cout << "业务逻辑处理成功: " << operation << std::endl;
}

int main() {
    std::cout << "=== 自定义异常和资源管理 ===" << std::endl;

    std::cout << "\n=== RAII资源管理 ===" << std::endl;
    try {
        DatabaseConnection db("localhost:3306/mydb");
        db.connect();
        db.query("SELECT * FROM users");

        throw std::runtime_error("模拟业务异常");

    } catch (const std::exception& e) {
        std::cout << "捕获异常: " << e.what() << std::endl;
    }

    std::cout << "\n=== 文件读取异常处理 ===" << std::endl;
    try {
        FileReader reader("nonexistent.txt");
        auto lines = reader.readLines();
        for (const auto& line : lines) {
            std::cout << line << std::endl;
        }
    } catch (const std::exception& e) {
        std::cout << "文件读取异常: " << e.what() << std::endl;
    }

    std::cout << "\n=== 数据验证异常 ===" << std::endl;
    struct UserData {
        std::string name;
        int age;
        std::string email;
    };

    std::vector<UserData> users = {
        {"张三", 25, "zhangsan@example.com"},
        {"", 30, "lisi@example.com"},
        {"王五", -5, "wangwu@example.com"},
        {"赵六", 200, "zhaoliu@example.com"},
        {"钱七", 35, "invalid-email"}
    };

    for (const auto& user : users) {
        try {
            validateUserData(user.name, user.age, user.email);
            std::cout << "用户数据验证通过: " << user.name << std::endl;
        } catch (const ValidationException& e) {
            std::cout << "验证失败 - 字段: " << e.getFieldName()
                      << ", 错误: " << e.what() << std::endl;
        }
    }

    std::cout << "\n=== 业务异常处理 ===" << std::endl;
    std::vector<std::string> operations = {
        "create", "read", "update", "delete",
        "invalid", "unauthorized", "not_found"
    };

    for (const auto& op : operations) {
        try {
            processBusinessLogic(op);
        } catch (const BusinessException& e) {
            std::cout << "业务异常 - 操作: " << op
                      << ", 错误码: " << e.getErrorCode()
                      << ", 消息: " << e.what() << std::endl;
        }
    }

    std::cout << "\n=== 异常链 ===" << std::endl;
    try {
        try {
            try {
                throw std::runtime_error("底层异常");
            } catch (const std::exception& e) {
                std::throw_with_nested(std::runtime_error("中间层异常: " + std::string(e.what())));
            }
        } catch (const std::exception& e) {
            std::throw_with_nested(std::runtime_error("顶层异常: " + std::string(e.what())));
        }
    } catch (const std::exception& e) {
        std::cout << "捕获异常链: " << e.what() << std::endl;

        std::exception_ptr nested = std::current_exception();
        while (nested) {
            try {
                std::rethrow_exception(nested);
            } catch (const std::exception& nestedEx) {
                std::cout << "  嵌套异常: " << nestedEx.what() << std::endl;
                nested = nullptr;
            }
        }
    }

    std::cout << "\n=== 异常安全保证 ===" << std::endl;
    class SafeContainer {
    private:
        std::vector<int> data;
        bool modified;

    public:
        SafeContainer() : modified(false) {}

        void addElement(int value) {
            data.push_back(value);
            modified = true;
        }

        void clear() noexcept {
            data.clear();
            modified = false;
        }

        size_t size() const noexcept {
            return data.size();
        }

        bool isModified() const noexcept {
            return modified;
        }
    };

    try {
        SafeContainer container;
        container.addElement(1);
        container.addElement(2);
        container.addElement(3);

        std::cout << "容器大小: " << container.size() << std::endl;
        std::cout << "是否修改: " << (container.isModified() ? "是" : "否") << std::endl;

        throw std::runtime_error("模拟异常");

    } catch (const std::exception& e) {
        std::cout << "异常处理: " << e.what() << std::endl;
    }

    return 0;
}