#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
#include <string>

int main() {
    std::cout << "=== Lambda表达式 ===" << std::endl;

    std::cout << "\n=== 基本Lambda语法 ===" << std::endl;
    auto sayHello = []() {
        std::cout << "Hello, Lambda!" << std::endl;
    };
    sayHello();

    auto add = [](int a, int b) {
        return a + b;
    };
    std::cout << "add(5, 3) = " << add(5, 3) << std::endl;

    auto multiply = [](int a, int b) -> int {
        return a * b;
    };
    std::cout << "multiply(4, 6) = " << multiply(4, 6) << std::endl;

    std::cout << "\n=== 捕获变量 ===" << std::endl;
    int x = 10;
    auto captureByValue = [x]() {
        std::cout << "捕获值: " << x << std::endl;
    };
    captureByValue();

    auto captureByReference = [&x]() {
        x *= 2;
        std::cout << "修改引用: " << x << std::endl;
    };
    captureByReference();
    std::cout << "原变量x: " << x << std::endl;

    int y = 5;
    auto mixedCapture = [x, &y]() {
        std::cout << "x(值): " << x << ", y(引用): " << y << std::endl;
        y *= 3;
    };
    mixedCapture();
    std::cout << "修改后y: " << y << std::endl;

    auto captureAllByValue = [=]() {
        std::cout << "捕获所有值: x=" << x << ", y=" << y << std::endl;
    };
    captureAllByValue();

    auto captureAllByReference = [&]() {
        x *= 2;
        y *= 2;
        std::cout << "修改所有引用: x=" << x << ", y=" << y << std::endl;
    };
    captureAllByReference();

    std::cout << "\n=== 可变Lambda ===" << std::endl;
    int counter = 0;
    auto increment = [counter]() mutable {
        counter++;
        return counter;
    };

    std::cout << "increment() = " << increment() << std::endl;
    std::cout << "increment() = " << increment() << std::endl;
    std::cout << "原counter: " << counter << std::endl;

    std::cout << "\n=== Lambda与STL算法 ===" << std::endl;
    std::vector<int> numbers = {5, 2, 8, 1, 9, 3, 7, 4, 6};

    std::cout << "原始数组: ";
    for (int num : numbers) {
        std::cout << num << " ";
    }
    std::cout << std::endl;

    std::sort(numbers.begin(), numbers.end());
    std::cout << "排序后: ";
    for (int num : numbers) {
        std::cout << num << " ";
    }
    std::cout << std::endl;

    std::sort(numbers.begin(), numbers.end(), [](int a, int b) {
        return a > b;
    });
    std::cout << "降序排序: ";
    for (int num : numbers) {
        std::cout << num << " ";
    }
    std::cout << std::endl;

    auto evenNumbers = std::count_if(numbers.begin(), numbers.end(), [](int num) {
        return num % 2 == 0;
    });
    std::cout << "偶数个数: " << evenNumbers << std::endl;

    auto firstGreaterThan5 = std::find_if(numbers.begin(), numbers.end(), [](int num) {
        return num > 5;
    });
    if (firstGreaterThan5 != numbers.end()) {
        std::cout << "第一个大于5的数: " << *firstGreaterThan5 << std::endl;
    }

    std::cout << "\n=== Lambda转换 ===" << std::endl;
    std::vector<int> squaredNumbers;
    std::transform(numbers.begin(), numbers.end(), std::back_inserter(squaredNumbers),
                   [](int num) { return num * num; });

    std::cout << "平方数组: ";
    for (int num : squaredNumbers) {
        std::cout << num << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== Lambda与函数对象 ===" << std::endl;
    std::function<int(int, int)> operation = [](int a, int b) {
        return a + b;
    };
    std::cout << "operation(5, 3) = " << operation(5, 3) << std::endl;

    operation = [](int a, int b) {
        return a * b;
    };
    std::cout << "operation(5, 3) = " << operation(5, 3) << std::endl;

    std::cout << "\n=== Lambda作为回调 ===" << std::endl;
    auto processNumbers = [](const std::vector<int>& nums,
                             std::function<void(int)> callback) {
        for (int num : nums) {
            callback(num);
        }
    };

    processNumbers(numbers, [](int num) {
        std::cout << "处理数字: " << num << std::endl;
    });

    processNumbers(numbers, [](int num) {
        if (num % 2 == 0) {
            std::cout << "偶数: " << num << std::endl;
        }
    });

    std::cout << "\n=== Lambda与字符串操作 ===" << std::endl;
    std::vector<std::string> words = {"hello", "world", "lambda", "cpp"};

    std::cout << "原始字符串: ";
    for (const auto& word : words) {
        std::cout << word << " ";
    }
    std::cout << std::endl;

    std::transform(words.begin(), words.end(), words.begin(),
                   [](const std::string& s) {
                       std::string result = s;
                       std::transform(result.begin(), result.end(), result.begin(), ::toupper);
                       return result;
                   });

    std::cout << "大写转换: ";
    for (const auto& word : words) {
        std::cout << word << " ";
    }
    std::cout << std::endl;

    std::sort(words.begin(), words.end(),
              [](const std::string& a, const std::string& b) {
                  return a.length() < b.length();
              });

    std::cout << "按长度排序: ";
    for (const auto& word : words) {
        std::cout << word << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== Lambda闭包 ===" << std::endl;
    auto createCounter = []() {
        int count = 0;
        return [count]() mutable {
            count++;
            return count;
        };
    };

    auto counter1 = createCounter();
    auto counter2 = createCounter();

    std::cout << "counter1: " << counter1() << ", " << counter1() << ", " << counter1() << std::endl;
    std::cout << "counter2: " << counter2() << ", " << counter2() << std::endl;

    std::cout << "\n=== Lambda递归 ===" << std::endl;
    std::function<int(int)> factorial = [&factorial](int n) {
        if (n <= 1) return 1;
        return n * factorial(n - 1);
    };

    std::cout << "factorial(5) = " << factorial(5) << std::endl;
    std::cout << "factorial(10) = " << factorial(10) << std::endl;

    std::cout << "\n=== Lambda性能优化 ===" << std::endl;
    auto efficientLambda = [](const std::vector<int>& vec) -> int {
        int sum = 0;
        for (int num : vec) {
            sum += num;
        }
        return sum;
    };

    std::vector<int> largeVector(1000);
    std::iota(largeVector.begin(), largeVector.end(), 1);

    int total = efficientLambda(largeVector);
    std::cout << "1到1000的和: " << total << std::endl;

    return 0;
}