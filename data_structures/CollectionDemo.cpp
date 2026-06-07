#include <iostream>
#include <vector>
#include <list>
#include <set>
#include <unordered_set>
#include <map>
#include <unordered_map>
#include <algorithm>

int main() {
    std::cout << "=== STL容器框架 ===" << std::endl;

    std::cout << "\n=== vector (动态数组) ===" << std::endl;
    std::vector<int> vec = {1, 2, 3, 4, 5};
    vec.push_back(6);
    vec.emplace_back(7);

    std::cout << "vector: ";
    for (int val : vec) {
        std::cout << val << " ";
    }
    std::cout << std::endl;

    std::cout << "大小: " << vec.size() << std::endl;
    std::cout << "容量: " << vec.capacity() << std::endl;
    std::cout << "第一个元素: " << vec.front() << std::endl;
    std::cout << "最后一个元素: " << vec.back() << std::endl;
    std::cout << "访问索引2: " << vec[2] << std::endl;

    vec.pop_back();
    std::cout << "pop_back后大小: " << vec.size() << std::endl;

    vec.insert(vec.begin() + 2, 100);
    std::cout << "insert后: ";
    for (int val : vec) {
        std::cout << val << " ";
    }
    std::cout << std::endl;

    vec.erase(vec.begin() + 2);
    std::cout << "erase后: ";
    for (int val : vec) {
        std::cout << val << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== list (双向链表) ===" << std::endl;
    std::list<int> lst = {1, 2, 3, 4, 5};
    lst.push_front(0);
    lst.push_back(6);

    std::cout << "list: ";
    for (int val : lst) {
        std::cout << val << " ";
    }
    std::cout << std::endl;

    lst.pop_front();
    lst.pop_back();

    auto it = lst.begin();
    std::advance(it, 2);
    lst.insert(it, 100);

    std::cout << "修改后list: ";
    for (int val : lst) {
        std::cout << val << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== set (有序集合) ===" << std::endl;
    std::set<int> s = {5, 2, 8, 1, 9, 3};
    s.insert(7);
    s.insert(2);

    std::cout << "set: ";
    for (int val : s) {
        std::cout << val << " ";
    }
    std::cout << std::endl;

    std::cout << "大小: " << s.size() << std::endl;
    std::cout << "查找5: " << (s.find(5) != s.end() ? "找到" : "未找到") << std::endl;
    std::cout << "查找10: " << (s.find(10) != s.end() ? "找到" : "未找到") << std::endl;

    s.erase(5);
    std::cout << "erase(5)后: ";
    for (int val : s) {
        std::cout << val << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== unordered_set (无序集合) ===" << std::endl;
    std::unordered_set<int> us = {5, 2, 8, 1, 9, 3};
    us.insert(7);

    std::cout << "unordered_set: ";
    for (int val : us) {
        std::cout << val << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== map (有序映射) ===" << std::endl;
    std::map<std::string, int> m;
    m["apple"] = 5;
    m["banana"] = 3;
    m["orange"] = 8;
    m.insert({"grape", 6});

    std::cout << "map:" << std::endl;
    for (const auto& pair : m) {
        std::cout << pair.first << ": " << pair.second << std::endl;
    }

    std::cout << "查找banana: " << m["banana"] << std::endl;
    std::cout << "查找pear: " << (m.find("pear") != m.end() ? "找到" : "未找到") << std::endl;

    m.erase("apple");
    std::cout << "erase(apple)后:" << std::endl;
    for (const auto& pair : m) {
        std::cout << pair.first << ": " << pair.second << std::endl;
    }

    std::cout << "\n=== unordered_map (无序映射) ===" << std::endl;
    std::unordered_map<std::string, int> um;
    um["red"] = 1;
    um["green"] = 2;
    um["blue"] = 3;

    std::cout << "unordered_map:" << std::endl;
    for (const auto& pair : um) {
        std::cout << pair.first << ": " << pair.second << std::endl;
    }

    std::cout << "\n=== 容器算法 ===" << std::endl;
    std::vector<int> numbers = {5, 2, 8, 1, 9, 3, 7, 4, 6};

    std::cout << "原始数组: ";
    for (int val : numbers) {
        std::cout << val << " ";
    }
    std::cout << std::endl;

    std::sort(numbers.begin(), numbers.end());
    std::cout << "排序后: ";
    for (int val : numbers) {
        std::cout << val << " ";
    }
    std::cout << std::endl;

    std::reverse(numbers.begin(), numbers.end());
    std::cout << "反转后: ";
    for (int val : numbers) {
        std::cout << val << " ";
    }
    std::cout << std::endl;

    auto found = std::find(numbers.begin(), numbers.end(), 5);
    if (found != numbers.end()) {
        std::cout << "找到5，位置: " << (found - numbers.begin()) << std::endl;
    }

    int count = std::count(numbers.begin(), numbers.end(), 5);
    std::cout << "计数5: " << count << std::endl;

    return 0;
}