#include <iostream>
#include <string>
#include <vector>
#include <memory>

class Drawable {
public:
    virtual ~Drawable() = default;
    virtual void draw() const = 0;
    virtual double getArea() const = 0;
};

class Shape : public Drawable {
protected:
    std::string name;

public:
    Shape(const std::string& name) : name(name) {}

    virtual ~Shape() {}

    std::string getName() const { return name; }

    void displayInfo() const {
        std::cout << "形状: " << name << ", 面积: " << getArea() << std::endl;
    }
};

class Circle : public Shape {
private:
    double radius;

public:
    Circle(double radius) : Shape("圆形"), radius(radius) {}

    void draw() const override {
        std::cout << "绘制圆形，半径: " << radius << std::endl;
    }

    double getArea() const override {
        return 3.14159 * radius * radius;
    }

    double getRadius() const { return radius; }
};

class Rectangle : public Shape {
private:
    double width;
    double height;

public:
    Rectangle(double width, double height) : Shape("矩形"), width(width), height(height) {}

    void draw() const override {
        std::cout << "绘制矩形，宽: " << width << ", 高: " << height << std::endl;
    }

    double getArea() const override {
        return width * height;
    }

    double getWidth() const { return width; }
    double getHeight() const { return height; }
};

class Colorable {
public:
    virtual ~Colorable() = default;
    virtual void setColor(const std::string& color) = 0;
    virtual std::string getColor() const = 0;
};

class ColoredCircle : public Circle, public Colorable {
private:
    std::string color;

public:
    ColoredCircle(double radius, const std::string& color)
        : Circle(radius), color(color) {}

    void setColor(const std::string& color) override {
        this->color = color;
    }

    std::string getColor() const override {
        return color;
    }

    void draw() const override {
        std::cout << "绘制" << color << "圆形，半径: " << getRadius() << std::endl;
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
    std::cout << "=== 接口和抽象类详解 ===" << std::endl;

    std::cout << "\n=== 抽象类 ===" << std::endl;
    std::cout << "Shape是抽象类，包含纯虚函数" << std::endl;

    std::cout << "\n=== 接口 (纯虚类) ===" << std::endl;
    std::cout << "Drawable是接口，只包含纯虚函数" << std::endl;

    std::cout << "\n=== 具体类实现 ===" << std::endl;
    Circle circle(5.0);
    circle.draw();
    circle.displayInfo();

    Rectangle rectangle(4.0, 6.0);
    rectangle.draw();
    rectangle.displayInfo();

    std::cout << "\n=== 多重继承 ===" << std::endl;
    ColoredCircle coloredCircle(3.0, "红色");
    coloredCircle.draw();
    coloredCircle.setColor("蓝色");
    std::cout << "修改颜色后: " << coloredCircle.getColor() << std::endl;

    std::cout << "\n=== 多态使用 ===" << std::endl;
    std::vector<std::unique_ptr<Drawable>> shapes;
    shapes.push_back(std::make_unique<Circle>(2.0));
    shapes.push_back(std::make_unique<Rectangle>(3.0, 4.0));
    shapes.push_back(std::make_unique<ColoredCircle>(1.5, "绿色"));

    for (const auto& shape : shapes) {
        shape->draw();
        std::cout << "面积: " << shape->getArea() << std::endl;
    }

    std::cout << "\n=== 抽象工厂模式 ===" << std::endl;
    ShapeFactory factory;
    auto factoryCircle = factory.createCircle(2.5);
    auto factoryRectangle = factory.createRectangle(2.0, 3.0);

    factoryCircle->draw();
    factoryRectangle->draw();

    std::cout << "\n=== 接口特性总结 ===" << std::endl;
    std::cout << "1. 接口只包含纯虚函数" << std::endl;
    std::cout << "2. 抽象类可以包含具体实现" << std::endl;
    std::cout << "3. C++支持多重继承" << std::endl;
    std::cout << "4. 纯虚函数使类成为抽象类" << std::endl;
    std::cout << "5. 虚析构函数确保正确释放资源" << std::endl;

    return 0;
}