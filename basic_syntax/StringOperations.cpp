#include <iostream>
#include <string>
#include <algorithm>

int main() {
    std::cout << "=== 字符串操作 ===" << std::endl;

    std::string str = "Hello World";

    std::cout << "\n=== 基本操作 ===" << std::endl;
    std::cout << "字符串: " << str << std::endl;
    std::cout << "长度: " << str.length() << std::endl;
    std::cout << "大小: " << str.size() << std::endl;
    std::cout << "是否为空: " << (str.empty() ? "是" : "否") << std::endl;

    std::cout << "\n=== 字符访问 ===" << std::endl;
    std::cout << "第一个字符: " << str[0] << std::endl;
    std::cout << "at(0): " << str.at(0) << std::endl;
    std::cout << "最后一个字符: " << str.back() << std::endl;
    std::cout << "第一个字符: " << str.front() << std::endl;

    std::cout << "\n=== 子串操作 ===" << std::endl;
    std::cout << "子串(0, 5): " << str.substr(0, 5) << std::endl;
    std::cout << "子串(6): " << str.substr(6) << std::endl;

    std::cout << "\n=== 查找操作 ===" << std::endl;
    std::cout << "查找'World': " << str.find("World") << std::endl;
    std::cout << "查找'Java': " << (str.find("Java") == std::string::npos ? "未找到" : "找到") << std::endl;
    std::cout << "从位置6查找'o': " << str.find('o', 6) << std::endl;

    std::cout << "\n=== 替换操作 ===" << std::endl;
    std::string replaced = str;
    replaced.replace(replaced.find("World"), 5, "C++");
    std::cout << "替换后: " << replaced << std::endl;

    std::cout << "\n=== 大小写转换 ===" << std::endl;
    std::string upper = str;
    std::transform(upper.begin(), upper.end(), upper.begin(), ::toupper);
    std::cout << "大写: " << upper << std::endl;

    std::string lower = str;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    std::cout << "小写: " << lower << std::endl;

    std::cout << "\n=== 添加和删除 ===" << std::endl;
    std::string s = "Hello";
    s.append(" World");
    std::cout << "append: " << s << std::endl;
    s.push_back('!');
    std::cout << "push_back: " << s << std::endl;
    s.pop_back();
    std::cout << "pop_back: " << s << std::endl;
    s.clear();
    std::cout << "clear后是否为空: " << (s.empty() ? "是" : "否") << std::endl;

    std::cout << "\n=== C风格字符串转换 ===" << std::endl;
    std::string cppStr = "C++ String";
    const char* cStr = cppStr.c_str();
    std::cout << "C风格字符串: " << cStr << std::endl;

    std::cout << "\n=== 字符串拼接 ===" << std::endl;
    std::string str1 = "Hello";
    std::string str2 = "World";
    std::string result = str1 + " " + str2;
    std::cout << "拼接结果: " << result << std::endl;

    return 0;
}