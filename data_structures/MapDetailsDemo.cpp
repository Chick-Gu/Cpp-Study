#include <iostream>
#include <map>
#include <unordered_map>
#include <string>

int main() {
    std::cout << "=== Map详解 ===" << std::endl;

    std::cout << "\n=== map (有序映射) ===" << std::endl;
    std::map<std::string, int> studentScores;

    studentScores["张三"] = 95;
    studentScores["李四"] = 88;
    studentScores["王五"] = 92;
    studentScores["赵六"] = 85;
    studentScores.insert({"钱七", 90});

    std::cout << "学生成绩:" << std::endl;
    for (const auto& pair : studentScores) {
        std::cout << pair.first << ": " << pair.second << "分" << std::endl;
    }

    std::cout << "\n=== map基本操作 ===" << std::endl;
    std::cout << "大小: " << studentScores.size() << std::endl;
    std::cout << "是否为空: " << (studentScores.empty() ? "是" : "否") << std::endl;

    std::cout << "\n查找张三: " << studentScores["张三"] << "分" << std::endl;
    std::cout << "查找李四: " << studentScores.at("李四") << "分" << std::endl;

    auto it = studentScores.find("王五");
    if (it != studentScores.end()) {
        std::cout << "找到王五: " << it->second << "分" << std::endl;
    }

    std::cout << "查找孙八: " << (studentScores.find("孙八") != studentScores.end() ? "找到" : "未找到") << std::endl;

    std::cout << "张三是否存在: " << (studentScores.count("张三") ? "是" : "否") << std::endl;
    std::cout << "孙八是否存在: " << (studentScores.count("孙八") ? "是" : "否") << std::endl;

    std::cout << "\n=== map修改操作 ===" << std::endl;
    studentScores["张三"] = 98;
    std::cout << "修改张三成绩: " << studentScores["张三"] << "分" << std::endl;

    studentScores.erase("李四");
    std::cout << "删除李四后的大小: " << studentScores.size() << std::endl;

    std::cout << "\n=== map遍历方式 ===" << std::endl;
    std::cout << "范围for遍历:" << std::endl;
    for (const auto& pair : studentScores) {
        std::cout << pair.first << ": " << pair.second << "分" << std::endl;
    }

    std::cout << "\n迭代器遍历:" << std::endl;
    for (auto iter = studentScores.begin(); iter != studentScores.end(); ++iter) {
        std::cout << iter->first << ": " << iter->second << "分" << std::endl;
    }

    std::cout << "\n反向迭代器遍历:" << std::endl;
    for (auto iter = studentScores.rbegin(); iter != studentScores.rend(); ++iter) {
        std::cout << iter->first << ": " << iter->second << "分" << std::endl;
    }

    std::cout << "\n=== unordered_map (无序映射) ===" << std::endl;
    std::unordered_map<std::string, int> hashMap;

    hashMap["apple"] = 5;
    hashMap["banana"] = 3;
    hashMap["orange"] = 8;
    hashMap["grape"] = 6;
    hashMap.insert({"pear", 4});

    std::cout << "水果库存:" << std::endl;
    for (const auto& pair : hashMap) {
        std::cout << pair.first << ": " << pair.second << "个" << std::endl;
    }

    std::cout << "\n=== unordered_map操作 ===" << std::endl;
    std::cout << "大小: " << hashMap.size() << std::endl;
    std::cout << "桶数量: " << hashMap.bucket_count() << std::endl;
    std::cout << "负载因子: " << hashMap.load_factor() << std::endl;

    std::cout << "查找apple: " << hashMap["apple"] << "个" << std::endl;
    std::cout << "查找banana: " << (hashMap.find("banana") != hashMap.end() ? "找到" : "未找到") << std::endl;

    hashMap["apple"] = 10;
    std::cout << "修改apple数量: " << hashMap["apple"] << "个" << std::endl;

    hashMap.erase("orange");
    std::cout << "删除orange后的大小: " << hashMap.size() << std::endl;

    std::cout << "\n=== multimap (允许重复键) ===" << std::endl;
    std::multimap<std::string, int> courseGrades;

    courseGrades.insert({"数学", 90});
    courseGrades.insert({"数学", 85});
    courseGrades.insert({"物理", 88});
    courseGrades.insert({"数学", 92});
    courseGrades.insert({"物理", 95});

    std::cout << "课程成绩:" << std::endl;
    for (const auto& pair : courseGrades) {
        std::cout << pair.first << ": " << pair.second << "分" << std::endl;
    }

    std::cout << "\n数学成绩数量: " << courseGrades.count("数学") << std::endl;

    auto range = courseGrades.equal_range("数学");
    std::cout << "所有数学成绩: ";
    for (auto it = range.first; it != range.second; ++it) {
        std::cout << it->second << " ";
    }
    std::cout << "分" << std::endl;

    std::cout << "\n=== 嵌套map ===" << std::endl;
    std::map<std::string, std::map<std::string, int>> classGrades;

    classGrades["一班"]["张三"] = 95;
    classGrades["一班"]["李四"] = 88;
    classGrades["二班"]["王五"] = 92;
    classGrades["二班"]["赵六"] = 85;

    std::cout << "班级成绩:" << std::endl;
    for (const auto& classPair : classGrades) {
        std::cout << classPair.first << ":" << std::endl;
        for (const auto& studentPair : classPair.second) {
            std::cout << "  " << studentPair.first << ": " << studentPair.second << "分" << std::endl;
        }
    }

    std::cout << "\n=== map性能比较 ===" << std::endl;
    std::cout << "map特点:" << std::endl;
    std::cout << "- 有序存储，按键排序" << std::endl;
    std::cout << "- 查找、插入、删除: O(log n)" << std::endl;
    std::cout << "- 适合需要有序遍历的场景" << std::endl;

    std::cout << "\nunordered_map特点:" << std::endl;
    std::cout << "- 无序存储，哈希表实现" << std::endl;
    std::cout << "- 平均查找、插入、删除: O(1)" << std::endl;
    std::cout << "- 最坏情况: O(n)" << std::endl;
    std::cout << "- 适合快速查找的场景" << std::endl;

    return 0;
}