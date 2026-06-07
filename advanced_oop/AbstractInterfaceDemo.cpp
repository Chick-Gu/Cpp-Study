#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Shape {
public:
    virtual ~Shape() = default;
    virtual double area() const = 0;
    virtual void draw() const = 0;
};

class Circle : public Shape {
private:
    double radius;

public:
    Circle(double r) : radius(r) {}

    double area() const override {
        return 3.14159 * radius * radius;
    }

    void draw() const override {
        std::cout << "绘制圆形，半径: " << radius << std::endl;
    }
};

class Rectangle : public Shape {
private:
    double width, height;

public:
    Rectangle(double w, double h) : width(w), height(h) {}

    double area() const override {
        return width * height;
    }

    void draw() const override {
        std::cout << "绘制矩形，宽: " << width << ", 高: " << height << std::endl;
    }
};

class AbstractFactory {
public:
    virtual ~AbstractFactory() = default;
    virtual std::unique_ptr<Shape> createCircle(double radius) = 0;
    virtual std::unique_ptr<Shape> createRectangle(double width, double height) = 0;
};

class ShapeFactory : public AbstractFactory {
public:
    std::unique_ptr<Shape> createCircle(double radius) override {
        return std::make_unique<Circle>(radius);
    }

    std::unique_ptr<Shape> createRectangle(double width, double height) override {
        return std::make_unique<Rectangle>(width, height);
    }
};

int main() {
    std::cout << "=== 抽象类与接口 ===" << std::endl;

    std::cout << "\n=== 抽象类 ===" << std::endl;
    std::cout << "Shape是抽象类，包含纯虚函数" << std::endl;
    std::cout << "不能直接实例化抽象类" << std::endl;

    std::cout << "\n=== 具体类实现 ===" << std::endl;
    Circle circle(5.0);
    circle.draw();
    std::cout << "面积: " << circle.area() << std::endl;

    Rectangle rectangle(4.0, 6.0);
    rectangle.draw();
    std::cout << "面积: " << rectangle.area() << std::endl;

    std::cout << "\n=== 多态使用 ===" << std::endl;
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Circle>(2.0));
    shapes.push_back(std::make_unique<Rectangle>(3.0, 4.0));
    shapes.push_back(std::make_unique<Circle>(1.5));

    for (const auto& shape : shapes) {
        shape->draw();
        std::cout << "面积: " << shape->area() << std::endl;
    }

    std::cout << "\n=== 抽象工厂模式 ===" << std::endl;
    ShapeFactory factory;
    auto factoryCircle = factory.createCircle(2.5);
    auto factoryRectangle = factory.createRectangle(2.0, 3.0);

    factoryCircle->draw();
    factoryRectangle->draw();

    std::cout << "\n=== 接口特性总结 ===" << std::endl;
    std::cout << "1. 抽象类包含纯虚函数" << std::endl;
    std::cout << "2. 纯虚函数使类成为抽象类" << std::endl;
    std::cout << "3. 抽象类不能被实例化" << std::endl;
    std::cout << "4. 派生类必须实现所有纯虚函数" << std::endl;
    std::cout << "5. 虚析构函数确保正确释放资源" << std::endl;
    std::cout << "6. 抽象类可以包含具体实现" << std::endl;

    return 0;
}