#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <filesystem>

namespace fs = std::filesystem;

int main() {
    std::cout << "=== 文件读写操作 ===" << std::endl;

    std::string filename = "test.txt";

    std::cout << "\n=== 写入文件 ===" << std::endl;
    std::ofstream outFile(filename);

    if (outFile.is_open()) {
        outFile << "Hello, C++ File I/O!" << std::endl;
        outFile << "这是第二行内容" << std::endl;
        outFile << "这是第三行内容" << std::endl;
        outFile.close();
        std::cout << "文件写入成功: " << filename << std::endl;
    } else {
        std::cerr << "无法创建文件: " << filename << std::endl;
        return 1;
    }

    std::cout << "\n=== 读取文件 (逐行) ===" << std::endl;
    std::ifstream inFile(filename);

    if (inFile.is_open()) {
        std::string line;
        int lineNumber = 1;
        while (std::getline(inFile, line)) {
            std::cout << "行 " << lineNumber << ": " << line << std::endl;
            lineNumber++;
        }
        inFile.close();
    } else {
        std::cerr << "无法打开文件: " << filename << std::endl;
        return 1;
    }

    std::cout << "\n=== 读取文件 (逐字符) ===" << std::endl;
    std::ifstream charFile(filename);

    if (charFile.is_open()) {
        char ch;
        int charCount = 0;
        while (charFile.get(ch)) {
            std::cout << ch;
            charCount++;
        }
        charFile.close();
        std::cout << "\n总字符数: " << charCount << std::endl;
    }

    std::cout << "\n=== 二进制文件操作 ===" << std::endl;
    std::string binaryFilename = "data.bin";

    std::vector<int> numbers = {1, 2, 3, 4, 5};

    std::ofstream binaryOut(binaryFilename, std::ios::binary);
    if (binaryOut.is_open()) {
        binaryOut.write(reinterpret_cast<const char*>(numbers.data()),
                       numbers.size() * sizeof(int));
        binaryOut.close();
        std::cout << "二进制文件写入成功: " << binaryFilename << std::endl;
    }

    std::vector<int> readNumbers(5);
    std::ifstream binaryIn(binaryFilename, std::ios::binary);
    if (binaryIn.is_open()) {
        binaryIn.read(reinterpret_cast<char*>(readNumbers.data()),
                     readNumbers.size() * sizeof(int));
        binaryIn.close();

        std::cout << "读取的数据: ";
        for (int num : readNumbers) {
            std::cout << num << " ";
        }
        std::cout << std::endl;
    }

    std::cout << "\n=== 文件追加模式 ===" << std::endl;
    std::ofstream appendFile(filename, std::ios::app);

    if (appendFile.is_open()) {
        appendFile << "这是追加的内容" << std::endl;
        appendFile.close();
        std::cout << "内容追加成功" << std::endl;
    }

    std::cout << "\n=== 文件状态检查 ===" << std::endl;
    std::ifstream checkFile(filename);
    if (checkFile.good()) {
        std::cout << "文件状态良好" << std::endl;
    }

    checkFile.seekg(0, std::ios::end);
    std::streampos fileSize = checkFile.tellg();
    std::cout << "文件大小: " << fileSize << " 字节" << std::endl;
    checkFile.close();

    std::cout << "\n=== 文件指针操作 ===" << std::endl;
    std::fstream posFile(filename, std::ios::in | std::ios::out);

    if (posFile.is_open()) {
        posFile.seekp(0, std::ios::end);
        std::streampos endPos = posFile.tellp();
        std::cout << "文件末尾位置: " << endPos << std::endl;

        posFile.seekg(0, std::ios::beg);
        std::cout << "移动到文件开头" << std::endl;

        std::string firstLine;
        std::getline(posFile, firstLine);
        std::cout << "第一行: " << firstLine << std::endl;

        posFile.close();
    }

    std::cout << "\n=== 格式化输出 ===" << std::endl;
    std::ofstream formatFile("formatted.txt");

    if (formatFile.is_open()) {
        int age = 25;
        double score = 95.5;
        std::string name = "张三";

        formatFile << "姓名: " << name << std::endl;
        formatFile << "年龄: " << age << std::endl;
        formatFile << "分数: " << score << std::endl;
        formatFile << "分数(固定2位小数): " << std::fixed << std::setprecision(2) << score << std::endl;
        formatFile << "分数(科学计数法): " << std::scientific << score << std::endl;

        formatFile.close();
        std::cout << "格式化文件写入成功" << std::endl;
    }

    std::cout << "\n=== 读取格式化数据 ===" << std::endl;
    std::ifstream formatIn("formatted.txt");

    if (formatIn.is_open()) {
        std::string line;
        while (std::getline(formatIn, line)) {
            std::cout << line << std::endl;
        }
        formatIn.close();
    }

    std::cout << "\n=== 文件系统操作 (C++17) ===" << std::endl;

    std::string dirName = "test_directory";
    if (!fs::exists(dirName)) {
        fs::create_directory(dirName);
        std::cout << "创建目录: " << dirName << std::endl;
    }

    std::string newFilename = dirName + "/newfile.txt";
    std::ofstream newFile(newFilename);
    newFile << "新文件内容" << std::endl;
    newFile.close();
    std::cout << "创建文件: " << newFilename << std::endl;

    if (fs::exists(filename)) {
        std::cout << "文件存在: " << filename << std::endl;
        std::cout << "文件大小: " << fs::file_size(filename) << " 字节" << std::endl;
    }

    std::cout << "\n当前目录内容:" << std::endl;
    for (const auto& entry : fs::directory_iterator(".")) {
        std::cout << entry.path().filename().string() << std::endl;
    }

    std::cout << "\n=== 清理测试文件 ===" << std::endl;
    fs::remove(filename);
    fs::remove(binaryFilename);
    fs::remove("formatted.txt");
    fs::remove_all(dirName);

    std::cout << "测试文件已清理" << std::endl;

    return 0;
}