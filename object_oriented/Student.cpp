#include <iostream>
#include <string>
#include <vector>

class Person {
protected:
    std::string name;
    int age;

public:
    Person(const std::string& name, int age) : name(name), age(age) {}

    virtual ~Person() {}

    virtual void introduce() const {
        std::cout << "我是" << name << "，今年" << age << "岁" << std::endl;
    }

    virtual void work() const {
        std::cout << name << "在工作" << std::endl;
    }
};

class Student : public Person {
private:
    std::string school;
    std::vector<std::string> courses;

public:
    Student(const std::string& name, int age, const std::string& school)
        : Person(name, age), school(school) {}

    void addCourse(const std::string& course) {
        courses.push_back(course);
    }

    void introduce() const override {
        std::cout << "我是学生" << name << "，今年" << age << "岁，就读于" << school << std::endl;
    }

    void work() const override {
        std::cout << name << "在学习" << std::endl;
    }

    void study() const {
        std::cout << name << "正在学习课程: ";
        for (const auto& course : courses) {
            std::cout << course << " ";
        }
        std::cout << std::endl;
    }

    std::string getSchool() const { return school; }
};

class Teacher : public Person {
private:
    std::string subject;
    double salary;

public:
    Teacher(const std::string& name, int age, const std::string& subject, double salary)
        : Person(name, age), subject(subject), salary(salary) {}

    void introduce() const override {
        std::cout << "我是老师" << name << "，今年" << age << "岁，教授" << subject << std::endl;
    }

    void work() const override {
        std::cout << name << "在教授" << subject << "课程" << std::endl;
    }

    void teach() const {
        std::cout << name << "正在给学生上课" << std::endl;
    }

    double getSalary() const { return salary; }
};

int main() {
    std::cout << "=== 继承与多态 ===" << std::endl;

    Student student("小明", 20, "清华大学");
    student.addCourse("C++程序设计");
    student.addCourse("数据结构");
    student.addCourse("算法分析");

    std::cout << "\n=== 学生信息 ===" << std::endl;
    student.introduce();
    student.work();
    student.study();

    Teacher teacher("王老师", 45, "计算机科学", 15000.0);

    std::cout << "\n=== 老师信息 ===" << std::endl;
    teacher.introduce();
    teacher.work();
    teacher.teach();

    std::cout << "\n=== 多态演示 ===" << std::endl;
    std::vector<Person*> people;
    people.push_back(&student);
    people.push_back(&teacher);

    for (const auto& person : people) {
        person->introduce();
        person->work();
    }

    std::cout << "\n=== 动态类型识别 ===" << std::endl;
    for (const auto& person : people) {
        if (auto* s = dynamic_cast<Student*>(person)) {
            std::cout << "这是一个学生，学校: " << s->getSchool() << std::endl;
        } else if (auto* t = dynamic_cast<Teacher*>(person)) {
            std::cout << "这是一个老师，工资: " << t->getSalary() << std::endl;
        }
    }

    return 0;
}