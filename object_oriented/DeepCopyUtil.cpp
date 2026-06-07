#include <iostream>
#include <string>
#include <memory>
#include <vector>

class DeepCopyUtil {
public:
    template<typename T>
    static std::unique_ptr<T> deepCopy(const T& obj) {
        return std::make_unique<T>(obj);
    }

    template<typename T>
    static std::vector<std::unique_ptr<T>> deepCopyVector(const std::vector<std::unique_ptr<T>>& vec) {
        std::vector<std::unique_ptr<T>> result;
        for (const auto& item : vec) {
            result.push_back(std::make_unique<T>(*item));
        }
        return result;
    }
};

class Data {
private:
    std::string name;
    std::vector<int> values;

public:
    Data(const std::string& name) : name(name) {}

    Data(const Data& other) : name(other.name), values(other.values) {
        std::cout << "Data深拷贝: " << name << std::endl;
    }

    Data& operator=(const Data& other) {
        if (this != &other) {
            name = other.name;
            values = other.values;
            std::cout << "Data赋值: " << name << std::endl;
        }
        return *this;
    }

    void addValue(int value) {
        values.push_back(value);
    }

    void display() const {
        std::cout << name << ": ";
        for (int val : values) {
            std::cout << val << " ";
        }
        std::cout << std::endl;
    }

    std::string getName() const { return name; }
};

int main() {
    std::cout << "=== 深拷贝工具类 ===" << std::endl;

    Data original("原始数据");
    original.addValue(1);
    original.addValue(2);
    original.addValue(3);

    std::cout << "\n=== 原始数据 ===" << std::endl;
    original.display();

    std::cout << "\n=== 使用工具类深拷贝 ===" << std::endl;
    auto copied = DeepCopyUtil::deepCopy(original);
    copied->addValue(4);

    std::cout << "原始数据: ";
    original.display();
    std::cout << "拷贝数据: ";
    copied->display();

    std::cout << "\n=== 深拷贝向量 ===" << std::endl;
    std::vector<std::unique_ptr<Data>> originalVector;
    originalVector.push_back(std::make_unique<Data>("数据1"));
    originalVector.push_back(std::make_unique<Data>("数据2"));

    originalVector[0]->addValue(10);
    originalVector[1]->addValue(20);

    std::cout << "原始向量:" << std::endl;
    for (const auto& item : originalVector) {
        item->display();
    }

    auto copiedVector = DeepCopyUtil::deepCopyVector(originalVector);
    copiedVector[0]->addValue(100);

    std::cout << "\n拷贝向量:" << std::endl;
    for (const auto& item : copiedVector) {
        item->display();
    }

    std::cout << "\n原始向量 (未改变):" << std::endl;
    for (const auto& item : originalVector) {
        item->display();
    }

    return 0;
}