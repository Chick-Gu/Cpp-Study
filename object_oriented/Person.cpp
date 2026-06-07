#include <iostream>
#include <string>
#include <memory>

class Person {
private:
    std::string name;
    int age;

public:
    Person(const std::string& name, int age) : name(name), age(age) {
        std::cout << "Person构造: " << name << std::endl;
    }

    Person(const Person& other) : name(other.name), age(other.age) {
        std::cout << "Person拷贝构造: " << name << std::endl;
    }

    Person& operator=(const Person& other) {
        if (this != &other) {
            name = other.name;
            age = other.age;
            std::cout << "Person赋值运算符: " << name << std::endl;
        }
        return *this;
    }

    ~Person() {
        std::cout << "Person析构: " << name << std::endl;
    }

    std::string getName() const { return name; }
    int getAge() const { return age; }

    void setAge(int age) {
        if (age > 0) {
            this->age = age;
        }
    }

    void introduce() const {
        std::cout << "我是" << name << "，今年" << age << "岁" << std::endl;
    }

    std::unique_ptr<Person> clone() const {
        return std::make_unique<Person>(*this);
    }
};

int main() {
    std::cout << "=== 类与封装 ===" << std::endl;

    Person person("张三", 25);
    person.introduce();

    std::cout << "\n=== 访问器方法 ===" << std::endl;
    std::cout << "姓名: " << person.getName() << std::endl;
    std::cout << "年龄: " << person.getAge() << std::endl;

    std::cout << "\n=== 修改器方法 ===" << std::endl;
    person.setAge(26);
    std::cout << "修改后年龄: " << person.getAge() << std::endl;

    std::cout << "\n=== 拷贝构造 ===" << std::endl;
    Person person2 = person;
    person2.introduce();

    std::cout << "\n=== 赋值运算符 ===" << std::endl;
    Person person3("李四", 30);
    person3 = person;
    person3.introduce();

    std::cout << "\n=== 克隆 (深拷贝) ===" << std::endl;
    auto clonedPerson = person.clone();
    clonedPerson->introduce();

    return 0;
}