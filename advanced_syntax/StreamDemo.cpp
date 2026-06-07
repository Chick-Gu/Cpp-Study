#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <string>
#include <functional>

class Person {
public:
    std::string name;
    int age;
    double score;

    Person(const std::string& n, int a, double s) : name(n), age(a), score(s) {}

    void display() const {
        std::cout << name << " (年龄: " << age << ", 分数: " << score << ")" << std::endl;
    }
};

int main() {
    std::cout << "=== STL算法 (类似Java Stream API) ===" << std::endl;

    std::vector<int> numbers = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    std::cout << "\n=== filter (过滤) ===" << std::endl;
    std::vector<int> evenNumbers;
    std::copy_if(numbers.begin(), numbers.end(), std::back_inserter(evenNumbers),
                 [](int num) { return num % 2 == 0; });

    std::cout << "偶数: ";
    for (int num : evenNumbers) {
        std::cout << num << " ";
    }
    std::cout << std::endl;

    std::vector<int> greaterThanFive;
    std::copy_if(numbers.begin(), numbers.end(), std::back_inserter(greaterThanFive),
                 [](int num) { return num > 5; });

    std::cout << "大于5的数: ";
    for (int num : greaterThanFive) {
        std::cout << num << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== map (映射) ===" << std::endl;
    std::vector<int> squared;
    std::transform(numbers.begin(), numbers.end(), std::back_inserter(squared),
                   [](int num) { return num * num; });

    std::cout << "平方: ";
    for (int num : squared) {
        std::cout << num << " ";
    }
    std::cout << std::endl;

    std::vector<int> doubled;
    std::transform(numbers.begin(), numbers.end(), std::back_inserter(doubled),
                   [](int num) { return num * 2; });

    std::cout << "加倍: ";
    for (int num : doubled) {
        std::cout << num << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== sorted (排序) ===" << std::endl;
    std::vector<int> unsorted = {5, 2, 8, 1, 9, 3, 7, 4, 6};
    std::cout << "排序前: ";
    for (int num : unsorted) {
        std::cout << num << " ";
    }
    std::cout << std::endl;

    std::sort(unsorted.begin(), unsorted.end());
    std::cout << "升序排序: ";
    for (int num : unsorted) {
        std::cout << num << " ";
    }
    std::cout << std::endl;

    std::sort(unsorted.begin(), unsorted.end(), std::greater<int>());
    std::cout << "降序排序: ";
    for (int num : unsorted) {
        std::cout << num << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== limit (限制) ===" << std::endl;
    std::vector<int> firstFive;
    std::copy_n(numbers.begin(), 5, std::back_inserter(firstFive));

    std::cout << "前5个数: ";
    for (int num : firstFive) {
        std::cout << num << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== collect (收集) ===" << std::endl;
    std::vector<int> result;
    std::copy(numbers.begin(), numbers.end(), std::back_inserter(result));

    std::cout << "收集结果: ";
    for (int num : result) {
        std::cout << num << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== reduce (归约) ===" << std::endl;
    int sum = std::accumulate(numbers.begin(), numbers.end(), 0);
    std::cout << "求和: " << sum << std::endl;

    int product = std::accumulate(numbers.begin(), numbers.end(), 1, std::multiplies<int>());
    std::cout << "求积: " << product << std::endl;

    std::cout << "\n=== forEach (遍历) ===" << std::endl;
    std::cout << "遍历输出: ";
    std::for_each(numbers.begin(), numbers.end(), [](int num) {
        std::cout << num << " ";
    });
    std::cout << std::endl;

    std::cout << "\n=== anyMatch, allMatch, noneMatch ===" << std::endl;
    bool anyEven = std::any_of(numbers.begin(), numbers.end(), [](int num) {
        return num % 2 == 0;
    });
    std::cout << "是否存在偶数: " << (anyEven ? "是" : "否") << std::endl;

    bool allPositive = std::all_of(numbers.begin(), numbers.end(), [](int num) {
        return num > 0;
    });
    std::cout << "是否全部为正数: " << (allPositive ? "是" : "否") << std::endl;

    bool noneNegative = std::none_of(numbers.begin(), numbers.end(), [](int num) {
        return num < 0;
    });
    std::cout << "是否没有负数: " << (noneNegative ? "是" : "否") << std::endl;

    std::cout << "\n=== findFirst, findAny ===" << std::endl;
    auto firstEven = std::find_if(numbers.begin(), numbers.end(), [](int num) {
        return num % 2 == 0;
    });
    if (firstEven != numbers.end()) {
        std::cout << "第一个偶数: " << *firstEven << std::endl;
    }

    auto firstGreaterThanFive = std::find_if(numbers.begin(), numbers.end(), [](int num) {
        return num > 5;
    });
    if (firstGreaterThanFive != numbers.end()) {
        std::cout << "第一个大于5的数: " << *firstGreaterThanFive << std::endl;
    }

    std::cout << "\n=== count (计数) ===" << std::endl;
    int evenCount = std::count_if(numbers.begin(), numbers.end(), [](int num) {
        return num % 2 == 0;
    });
    std::cout << "偶数个数: " << evenCount << std::endl;

    int greaterThanFiveCount = std::count_if(numbers.begin(), numbers.end(), [](int num) {
        return num > 5;
    });
    std::cout << "大于5的个数: " << greaterThanFiveCount << std::endl;

    std::cout << "\n=== max, min ===" << std::endl;
    auto maxElement = std::max_element(numbers.begin(), numbers.end());
    std::cout << "最大值: " << *maxElement << std::endl;

    auto minElement = std::min_element(numbers.begin(), numbers.end());
    std::cout << "最小值: " << *minElement << std::endl;

    std::cout << "\n=== distinct (去重) ===" << std::endl;
    std::vector<int> duplicates = {1, 2, 2, 3, 3, 3, 4, 4, 5};
    std::sort(duplicates.begin(), duplicates.end());
    auto last = std::unique(duplicates.begin(), duplicates.end());
    duplicates.erase(last, duplicates.end());

    std::cout << "去重后: ";
    for (int num : duplicates) {
        std::cout << num << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== 对象流操作 ===" << std::endl;
    std::vector<Person> people = {
        {"张三", 25, 95.5},
        {"李四", 30, 88.0},
        {"王五", 28, 92.5},
        {"赵六", 35, 85.0},
        {"钱七", 22, 90.0}
    };

    std::cout << "年龄大于25的人:" << std::endl;
    std::for_each(people.begin(), people.end(), [](const Person& p) {
        if (p.age > 25) {
            p.display();
        }
    });

    std::cout << "\n按分数排序:" << std::endl;
    std::sort(people.begin(), people.end(),
              [](const Person& a, const Person& b) {
                  return a.score > b.score;
              });

    for (const auto& person : people) {
        person.display();
    }

    std::cout << "\n=== 链式操作 ===" << std::endl;
    std::vector<int> chainResult;

    std::vector<int> source = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    std::copy_if(source.begin(), source.end(), std::back_inserter(chainResult),
                 [](int num) { return num % 2 == 0; });

    std::transform(chainResult.begin(), chainResult.end(), chainResult.begin(),
                   [](int num) { return num * num; });

    std::sort(chainResult.begin(), chainResult.end(), std::greater<int>());

    std::cout << "链式操作结果 (偶数平方降序): ";
    for (int num : chainResult) {
        std::cout << num << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== 分组操作 ===" << std::endl;
    std::map<std::string, std::vector<Person>> groupedByAge;

    for (const auto& person : people) {
        std::string ageGroup = person.age < 25 ? "青年" :
                              person.age < 35 ? "中年" : "老年";
        groupedByAge[ageGroup].push_back(person);
    }

    for (const auto& group : groupedByAge) {
        std::cout << group.first << ":" << std::endl;
        for (const auto& person : group.second) {
            std::cout << "  ";
            person.display();
        }
    }

    return 0;
}