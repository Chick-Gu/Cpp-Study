#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <memory>
#include <cstring>

class Person {
public:
    std::string name;
    int age;
    double score;

    Person(const std::string& n = "", int a = 0, double s = 0.0)
        : name(n), age(a), score(s) {}

    void display() const {
        std::cout << "姓名: " << name << ", 年龄: " << age << ", 分数: " << score << std::endl;
    }
};

std::vector<std::string> splitString(const std::string& str, char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream ss(str);
    std::string token;

    while (std::getline(ss, token, delimiter)) {
        tokens.push_back(token);
    }

    return tokens;
}

void writeCSV(const std::string& filename, const std::vector<Person>& people) {
    std::ofstream file(filename);

    if (file.is_open()) {
        file << "姓名,年龄,分数" << std::endl;

        for (const auto& person : people) {
            file << person.name << "," << person.age << "," << person.score << std::endl;
        }

        file.close();
        std::cout << "CSV文件写入成功: " << filename << std::endl;
    } else {
        std::cerr << "无法创建CSV文件: " << filename << std::endl;
    }
}

std::vector<Person> readCSV(const std::string& filename) {
    std::vector<Person> people;
    std::ifstream file(filename);

    if (file.is_open()) {
        std::string line;

        std::getline(file, line);

        while (std::getline(file, line)) {
            auto tokens = splitString(line, ',');
            if (tokens.size() == 3) {
                Person person;
                person.name = tokens[0];
                person.age = std::stoi(tokens[1]);
                person.score = std::stod(tokens[2]);
                people.push_back(person);
            }
        }

        file.close();
        std::cout << "CSV文件读取成功，共 " << people.size() << " 条记录" << std::endl;
    } else {
        std::cerr << "无法打开CSV文件: " << filename << std::endl;
    }

    return people;
}

void serializeBinary(const std::string& filename, const std::vector<Person>& people) {
    std::ofstream file(filename, std::ios::binary);

    if (file.is_open()) {
        size_t count = people.size();
        file.write(reinterpret_cast<const char*>(&count), sizeof(count));

        for (const auto& person : people) {
            size_t nameLength = person.name.size();
            file.write(reinterpret_cast<const char*>(&nameLength), sizeof(nameLength));
            file.write(person.name.c_str(), nameLength);
            file.write(reinterpret_cast<const char*>(&person.age), sizeof(person.age));
            file.write(reinterpret_cast<const char*>(&person.score), sizeof(person.score));
        }

        file.close();
        std::cout << "二进制序列化成功: " << filename << std::endl;
    }
}

std::vector<Person> deserializeBinary(const std::string& filename) {
    std::vector<Person> people;
    std::ifstream file(filename, std::ios::binary);

    if (file.is_open()) {
        size_t count;
        file.read(reinterpret_cast<char*>(&count), sizeof(count));

        for (size_t i = 0; i < count; i++) {
            Person person;

            size_t nameLength;
            file.read(reinterpret_cast<char*>(&nameLength), sizeof(nameLength));

            person.name.resize(nameLength);
            file.read(&person.name[0], nameLength);

            file.read(reinterpret_cast<char*>(&person.age), sizeof(person.age));
            file.read(reinterpret_cast<char*>(&person.score), sizeof(person.score));

            people.push_back(person);
        }

        file.close();
        std::cout << "二进制反序列化成功，共 " << people.size() << " 条记录" << std::endl;
    }

    return people;
}

void stringStreamDemo() {
    std::cout << "\n=== 字符串流操作 ===" << std::endl;

    std::stringstream ss;

    ss << "姓名: " << "张三" << ", ";
    ss << "年龄: " << 25 << ", ";
    ss << "分数: " << 95.5;

    std::string result = ss.str();
    std::cout << "字符串流结果: " << result << std::endl;

    std::stringstream parseStream("10 20 30 40 50");
    std::vector<int> numbers;
    int num;

    while (parseStream >> num) {
        numbers.push_back(num);
    }

    std::cout << "解析的数字: ";
    for (int n : numbers) {
        std::cout << n << " ";
    }
    std::cout << std::endl;
}

void filePositionDemo() {
    std::cout << "\n=== 文件位置操作 ===" << std::endl;

    std::string filename = "position_test.txt";
    std::ofstream file(filename);

    if (file.is_open()) {
        file << "第一行内容" << std::endl;
        file << "第二行内容" << std::endl;
        file << "第三行内容" << std::endl;
        file.close();
    }

    std::fstream rwFile(filename, std::ios::in | std::ios::out);

    if (rwFile.is_open()) {
        rwFile.seekg(0, std::ios::end);
        std::streampos fileSize = rwFile.tellg();
        std::cout << "文件大小: " << fileSize << " 字节" << std::endl;

        rwFile.seekg(0, std::ios::beg);
        std::string line;
        std::getline(rwFile, line);
        std::cout << "第一行: " << line << std::endl;

        rwFile.seekp(0, std::ios::end);
        rwFile << "追加的内容" << std::endl;

        rwFile.seekg(0, std::ios::beg);
        std::cout << "\n修改后的文件内容:" << std::endl;
        while (std::getline(rwFile, line)) {
            std::cout << line << std::endl;
        }

        rwFile.close();
    }
}

void bufferDemo() {
    std::cout << "\n=== 缓冲区操作 ===" << std::endl;

    std::string filename = "buffer_test.txt";
    const int bufferSize = 1024;
    char buffer[bufferSize];

    std::ofstream outFile(filename);
    if (outFile.is_open()) {
        outFile.rdbuf()->pubsetbuf(buffer, bufferSize);
        outFile << "这是缓冲区测试内容" << std::endl;
        outFile << "使用自定义缓冲区大小: " << bufferSize << " 字节" << std::endl;
        outFile.close();
        std::cout << "使用缓冲区写入成功" << std::endl;
    }

    std::ifstream inFile(filename);
    if (inFile.is_open()) {
        inFile.rdbuf()->pubsetbuf(buffer, bufferSize);

        std::string content;
        std::string line;
        while (std::getline(inFile, line)) {
            content += line + "\n";
        }

        std::cout << "缓冲区读取内容:\n" << content << std::endl;
        inFile.close();
    }
}

int main() {
    std::cout << "=== 高级IO操作和序列化 ===" << std::endl;

    std::cout << "\n=== CSV文件操作 ===" << std::endl;
    std::vector<Person> people = {
        {"张三", 25, 95.5},
        {"李四", 30, 88.0},
        {"王五", 28, 92.5},
        {"赵六", 35, 85.0}
    };

    std::string csvFile = "people.csv";
    writeCSV(csvFile, people);

    auto loadedPeople = readCSV(csvFile);
    std::cout << "\n从CSV加载的人员信息:" << std::endl;
    for (const auto& person : loadedPeople) {
        person.display();
    }

    std::cout << "\n=== 二进制序列化 ===" << std::endl;
    std::string binaryFile = "people.bin";
    serializeBinary(binaryFile, people);

    auto deserializedPeople = deserializeBinary(binaryFile);
    std::cout << "\n反序列化的人员信息:" << std::endl;
    for (const auto& person : deserializedPeople) {
        person.display();
    }

    stringStreamDemo();
    filePositionDemo();
    bufferDemo();

    std::cout << "\n=== 清理测试文件 ===" << std::endl;
    std::remove(csvFile.c_str());
    std::remove(binaryFile.c_str());
    std::remove("position_test.txt");
    std::remove("buffer_test.txt");

    std::cout << "测试文件已清理" << std::endl;

    return 0;
}