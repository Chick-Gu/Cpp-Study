#include <iostream>
#include <array>
#include <algorithm>
#include <numeric>

int main() {
    std::cout << "=== 数组操作 ===" << std::endl;

    std::cout << "\n=== C风格数组 ===" << std::endl;
    int cArray[] = {1, 2, 3, 4, 5};
    int cArraySize = sizeof(cArray) / sizeof(cArray[0]);

    std::cout << "C风格数组: ";
    for (int i = 0; i < cArraySize; i++) {
        std::cout << cArray[i] << " ";
    }
    std::cout << std::endl;

    std::cout << "数组大小: " << cArraySize << std::endl;

    std::cout << "\n=== std::array (C++11) ===" << std::endl;
    std::array<int, 5> arr = {10, 20, 30, 40, 50};

    std::cout << "std::array: ";
    for (int val : arr) {
        std::cout << val << " ";
    }
    std::cout << std::endl;

    std::cout << "数组大小: " << arr.size() << std::endl;
    std::cout << "第一个元素: " << arr.front() << std::endl;
    std::cout << "最后一个元素: " << arr.back() << std::endl;
    std::cout << "访问索引2: " << arr[2] << std::endl;
    std::cout << "at(2): " << arr.at(2) << std::endl;

    std::cout << "\n=== 数组修改 ===" << std::endl;
    arr[0] = 100;
    arr.fill(0);
    std::cout << "fill(0)后: ";
    for (int val : arr) {
        std::cout << val << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== 数组排序 ===" << std::endl;
    std::array<int, 6> unsorted = {5, 2, 8, 1, 9, 3};
    std::cout << "排序前: ";
    for (int val : unsorted) {
        std::cout << val << " ";
    }
    std::cout << std::endl;

    std::sort(unsorted.begin(), unsorted.end());
    std::cout << "排序后: ";
    for (int val : unsorted) {
        std::cout << val << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== 数组查找 ===" << std::endl;
    auto it = std::find(unsorted.begin(), unsorted.end(), 5);
    if (it != unsorted.end()) {
        std::cout << "找到5，位置: " << (it - unsorted.begin()) << std::endl;
    }

    bool found = std::binary_search(unsorted.begin(), unsorted.end(), 8);
    std::cout << "二分查找8: " << (found ? "找到" : "未找到") << std::endl;

    std::cout << "\n=== 数组统计 ===" << std::endl;
    std::array<int, 5> numbers = {1, 2, 3, 4, 5};
    int sum = std::accumulate(numbers.begin(), numbers.end(), 0);
    std::cout << "求和: " << sum << std::endl;

    int count = std::count(numbers.begin(), numbers.end(), 3);
    std::cout << "计数3: " << count << std::endl;

    auto minmax = std::minmax_element(numbers.begin(), numbers.end());
    std::cout << "最小值: " << *minmax.first << ", 最大值: " << *minmax.second << std::endl;

    std::cout << "\n=== 数组遍历方式 ===" << std::endl;
    std::array<int, 4> demo = {1, 2, 3, 4};

    std::cout << "索引遍历: ";
    for (size_t i = 0; i < demo.size(); i++) {
        std::cout << demo[i] << " ";
    }
    std::cout << std::endl;

    std::cout << "迭代器遍历: ";
    for (auto it = demo.begin(); it != demo.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;

    std::cout << "范围for遍历: ";
    for (int val : demo) {
        std::cout << val << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== 二维数组 ===" << std::endl;
    std::array<std::array<int, 3>, 2> matrix = {{
        {1, 2, 3},
        {4, 5, 6}
    }};

    std::cout << "二维数组:" << std::endl;
    for (const auto& row : matrix) {
        for (int val : row) {
            std::cout << val << " ";
        }
        std::cout << std::endl;
    }

    return 0;
}