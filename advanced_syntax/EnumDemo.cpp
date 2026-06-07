#include <iostream>
#include <string>
#include <vector>

enum class Color {
    RED,
    GREEN,
    BLUE
};

enum class Size {
    SMALL,
    MEDIUM,
    LARGE
};

enum class Status {
    PENDING,
    PROCESSING,
    COMPLETED,
    FAILED
};

std::string colorToString(Color color) {
    switch (color) {
        case Color::RED: return "红色";
        case Color::GREEN: return "绿色";
        case Color::BLUE: return "蓝色";
        default: return "未知";
    }
}

std::string sizeToString(Size size) {
    switch (size) {
        case Size::SMALL: return "小号";
        case Size::MEDIUM: return "中号";
        case Size::LARGE: return "大号";
        default: return "未知";
    }
}

std::string statusToString(Status status) {
    switch (status) {
        case Status::PENDING: return "待处理";
        case Status::PROCESSING: return "处理中";
        case Status::COMPLETED: return "已完成";
        case Status::FAILED: return "失败";
        default: return "未知";
    }
}

class Product {
private:
    std::string name;
    Color color;
    Size size;
    double price;
    Status status;

public:
    Product(const std::string& n, Color c, Size s, double p, Status st)
        : name(n), color(c), size(s), price(p), status(st) {}

    void display() const {
        std::cout << "产品: " << name
                  << ", 颜色: " << colorToString(color)
                  << ", 尺寸: " << sizeToString(size)
                  << ", 价格: " << price
                  << ", 状态: " << statusToString(status) << std::endl;
    }

    std::string getName() const { return name; }
    Color getColor() const { return color; }
    Size getSize() const { return size; }
    double getPrice() const { return price; }
    Status getStatus() const { return status; }

    void setStatus(Status st) { status = st; }
};

enum class Direction {
    NORTH,
    SOUTH,
    EAST,
    WEST
};

class Robot {
private:
    int x, y;
    Direction direction;

public:
    Robot() : x(0), y(0), direction(Direction::NORTH) {}

    void move(int steps) {
        switch (direction) {
            case Direction::NORTH: y += steps; break;
            case Direction::SOUTH: y -= steps; break;
            case Direction::EAST: x += steps; break;
            case Direction::WEST: x -= steps; break;
        }
    }

    void turnLeft() {
        switch (direction) {
            case Direction::NORTH: direction = Direction::WEST; break;
            case Direction::WEST: direction = Direction::SOUTH; break;
            case Direction::SOUTH: direction = Direction::EAST; break;
            case Direction::EAST: direction = Direction::NORTH; break;
        }
    }

    void turnRight() {
        switch (direction) {
            case Direction::NORTH: direction = Direction::EAST; break;
            case Direction::EAST: direction = Direction::SOUTH; break;
            case Direction::SOUTH: direction = Direction::WEST; break;
            case Direction::WEST: direction = Direction::NORTH; break;
        }
    }

    void display() const {
        std::cout << "机器人位置: (" << x << ", " << y << "), 方向: ";
        switch (direction) {
            case Direction::NORTH: std::cout << "北"; break;
            case Direction::SOUTH: std::cout << "南"; break;
            case Direction::EAST: std::cout << "东"; break;
            case Direction::WEST: std::cout << "西"; break;
        }
        std::cout << std::endl;
    }
};

enum class Weekday {
    MONDAY,
    TUESDAY,
    WEDNESDAY,
    THURSDAY,
    FRIDAY,
    SATURDAY,
    SUNDAY
};

std::string weekdayToString(Weekday day) {
    switch (day) {
        case Weekday::MONDAY: return "星期一";
        case Weekday::TUESDAY: return "星期二";
        case Weekday::WEDNESDAY: return "星期三";
        case Weekday::THURSDAY: return "星期四";
        case Weekday::FRIDAY: return "星期五";
        case Weekday::SATURDAY: return "星期六";
        case Weekday::SUNDAY: return "星期日";
        default: return "未知";
    }
}

bool isWeekend(Weekday day) {
    return day == Weekday::SATURDAY || day == Weekday::SUNDAY;
}

bool isWorkday(Weekday day) {
    return !isWeekend(day);
}

int main() {
    std::cout << "=== 枚举 ===" << std::endl;

    std::cout << "\n=== 基本枚举使用 ===" << std::endl;
    Color favoriteColor = Color::BLUE;
    std::cout << "喜欢的颜色: " << colorToString(favoriteColor) << std::endl;

    Size shirtSize = Size::MEDIUM;
    std::cout << "衬衫尺寸: " << sizeToString(shirtSize) << std::endl;

    Status orderStatus = Status::PROCESSING;
    std::cout << "订单状态: " << statusToString(orderStatus) << std::endl;

    std::cout << "\n=== 枚举比较 ===" << std::endl;
    Color color1 = Color::RED;
    Color color2 = Color::GREEN;

    if (color1 == color2) {
        std::cout << "颜色相同" << std::endl;
    } else {
        std::cout << "颜色不同" << std::endl;
    }

    if (color1 < color2) {
        std::cout << colorToString(color1) << " 在 " << colorToString(color2) << " 之前" << std::endl;
    }

    std::cout << "\n=== 枚举与类结合 ===" << std::endl;
    std::vector<Product> products = {
        {"T恤", Color::RED, Size::MEDIUM, 99.0, Status::COMPLETED},
        {"牛仔裤", Color::BLUE, Size::LARGE, 199.0, Status::PROCESSING},
        {"运动鞋", Color::GREEN, Size::SMALL, 299.0, Status::PENDING},
        {"外套", Color::BLUE, Size::MEDIUM, 399.0, Status::FAILED}
    };

    std::cout << "产品列表:" << std::endl;
    for (const auto& product : products) {
        product.display();
    }

    std::cout << "\n=== 按状态筛选 ===" << std::endl;
    std::cout << "已完成的产品:" << std::endl;
    for (const auto& product : products) {
        if (product.getStatus() == Status::COMPLETED) {
            product.display();
        }
    }

    std::cout << "\n=== 按颜色筛选 ===" << std::endl;
    std::cout << "蓝色产品:" << std::endl;
    for (const auto& product : products) {
        if (product.getColor() == Color::BLUE) {
            product.display();
        }
    }

    std::cout << "\n=== 枚举状态转换 ===" << std::endl;
    for (auto& product : products) {
        if (product.getStatus() == Status::PENDING) {
            product.setStatus(Status::PROCESSING);
            std::cout << product.getName() << " 状态更新为: " << statusToString(product.getStatus()) << std::endl;
        }
    }

    std::cout << "\n=== 方向枚举应用 ===" << std::endl;
    Robot robot;
    robot.display();

    robot.move(5);
    robot.display();

    robot.turnRight();
    robot.move(3);
    robot.display();

    robot.turnRight();
    robot.move(2);
    robot.display();

    robot.turnLeft();
    robot.move(4);
    robot.display();

    std::cout << "\n=== 星期枚举应用 ===" << std::endl;
    std::vector<Weekday> weekdays = {
        Weekday::MONDAY,
        Weekday::TUESDAY,
        Weekday::WEDNESDAY,
        Weekday::THURSDAY,
        Weekday::FRIDAY,
        Weekday::SATURDAY,
        Weekday::SUNDAY
    };

    std::cout << "一周安排:" << std::endl;
    for (auto day : weekdays) {
        std::cout << weekdayToString(day) << " - ";
        if (isWorkday(day)) {
            std::cout << "工作日";
        } else {
            std::cout << "周末";
        }
        std::cout << std::endl;
    }

    std::cout << "\n=== 枚举遍历 ===" << std::endl;
    std::cout << "所有颜色: ";
    for (int i = 0; i <= 2; i++) {
        Color color = static_cast<Color>(i);
        std::cout << colorToString(color) << " ";
    }
    std::cout << std::endl;

    std::cout << "所有尺寸: ";
    for (int i = 0; i <= 2; i++) {
        Size size = static_cast<Size>(i);
        std::cout << sizeToString(size) << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== 枚举与switch语句 ===" << std::endl;
    Status testStatus = Status::COMPLETED;
    switch (testStatus) {
        case Status::PENDING:
            std::cout << "订单待处理" << std::endl;
            break;
        case Status::PROCESSING:
            std::cout << "订单处理中" << std::endl;
            break;
        case Status::COMPLETED:
            std::cout << "订单已完成" << std::endl;
            break;
        case Status::FAILED:
            std::cout << "订单失败" << std::endl;
            break;
    }

    return 0;
}