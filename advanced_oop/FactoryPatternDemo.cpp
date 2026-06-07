#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Product {
public:
    virtual ~Product() = default;
    virtual void use() = 0;
    virtual std::string getName() const = 0;
};

class ConcreteProductA : public Product {
public:
    void use() override {
        std::cout << "使用产品A" << std::endl;
    }

    std::string getName() const override {
        return "产品A";
    }
};

class ConcreteProductB : public Product {
public:
    void use() override {
        std::cout << "使用产品B" << std::endl;
    }

    std::string getName() const override {
        return "产品B";
    }
};

class Factory {
public:
    virtual ~Factory() = default;
    virtual std::unique_ptr<Product> createProduct(const std::string& type) = 0;
};

class SimpleFactory : public Factory {
public:
    std::unique_ptr<Product> createProduct(const std::string& type) override {
        if (type == "A") {
            return std::make_unique<ConcreteProductA>();
        } else if (type == "B") {
            return std::make_unique<ConcreteProductB>();
        } else {
            throw std::invalid_argument("未知产品类型: " + type);
        }
    }
};

class Shape {
public:
    virtual ~Shape() = default;
    virtual void draw() = 0;
    virtual double area() = 0;
};

class Circle : public Shape {
private:
    double radius;

public:
    Circle(double r) : radius(r) {}

    void draw() override {
        std::cout << "绘制圆形，半径: " << radius << std::endl;
    }

    double area() override {
        return 3.14159 * radius * radius;
    }
};

class Rectangle : public Shape {
private:
    double width, height;

public:
    Rectangle(double w, double h) : width(w), height(h) {}

    void draw() override {
        std::cout << "绘制矩形，宽: " << width << ", 高: " << height << std::endl;
    }

    double area() override {
        return width * height;
    }
};

class ShapeFactory {
public:
    static std::unique_ptr<Shape> createCircle(double radius) {
        return std::make_unique<Circle>(radius);
    }

    static std::unique_ptr<Shape> createRectangle(double width, double height) {
        return std::make_unique<Rectangle>(width, height);
    }
};

class Logger {
public:
    virtual ~Logger() = default;
    virtual void log(const std::string& message) = 0;
};

class ConsoleLogger : public Logger {
public:
    void log(const std::string& message) override {
        std::cout << "[控制台] " << message << std::endl;
    }
};

class FileLogger : public Logger {
private:
    std::string filename;

public:
    FileLogger(const std::string& file) : filename(file) {}

    void log(const std::string& message) override {
        std::cout << "[文件: " << filename << "] " << message << std::endl;
    }
};

class DatabaseLogger : public Logger {
private:
    std::string connectionString;

public:
    DatabaseLogger(const std::string& connStr) : connectionString(connStr) {}

    void log(const std::string& message) override {
        std::cout << "[数据库: " << connectionString << "] " << message << std::endl;
    }
};

class LoggerFactory {
public:
    static std::unique_ptr<Logger> createLogger(const std::string& type) {
        if (type == "console") {
            return std::make_unique<ConsoleLogger>();
        } else if (type == "file") {
            return std::make_unique<FileLogger>("app.log");
        } else if (type == "database") {
            return std::make_unique<DatabaseLogger>("localhost:3306");
        } else {
            throw std::invalid_argument("未知日志类型: " + type);
        }
    }
};

int main() {
    std::cout << "=== 工厂模式 ===" << std::endl;

    std::cout << "\n=== 简单工厂模式 ===" << std::endl;
    SimpleFactory factory;

    auto productA = factory.createProduct("A");
    productA->use();
    std::cout << "产品名称: " << productA->getName() << std::endl;

    auto productB = factory.createProduct("B");
    productB->use();
    std::cout << "产品名称: " << productB->getName() << std::endl;

    try {
        auto productC = factory.createProduct("C");
    } catch (const std::exception& e) {
        std::cout << "异常: " << e.what() << std::endl;
    }

    std::cout << "\n=== 静态工厂方法 ===" << std::endl;
    auto circle = ShapeFactory::createCircle(5.0);
    circle->draw();
    std::cout << "面积: " << circle->area() << std::endl;

    auto rectangle = ShapeFactory::createRectangle(4.0, 6.0);
    rectangle->draw();
    std::cout << "面积: " << rectangle->area() << std::endl;

    std::cout << "\n=== 工厂方法模式 ===" << std::endl;
    std::vector<std::unique_ptr<Logger>> loggers;

    loggers.push_back(LoggerFactory::createLogger("console"));
    loggers.push_back(LoggerFactory::createLogger("file"));
    loggers.push_back(LoggerFactory::createLogger("database"));

    for (const auto& logger : loggers) {
        logger->log("这是一条日志消息");
    }

    std::cout << "\n=== 工厂模式优势 ===" << std::endl;
    std::cout << "1. 解耦对象的创建和使用" << std::endl;
    std::cout << "2. 符合开闭原则，易于扩展" << std::endl;
    std::cout << "3. 代码复用，统一创建逻辑" << std::endl;
    std::cout << "4. 便于管理复杂对象创建过程" << std::endl;
    std::cout << "5. 可以隐藏具体实现类" << std::endl;

    std::cout << "\n=== 工厂模式应用场景 ===" << std::endl;
    std::cout << "1. 无法预知对象确切类别" << std::endl;
    std::cout << "2. 需要大量创建相似对象" << std::endl;
    std::cout << "3. 希望将创建逻辑集中管理" << std::endl;
    std::cout << "4. 需要提供扩展性，支持新产品类型" << std::endl;

    return 0;
}