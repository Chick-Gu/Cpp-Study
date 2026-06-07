#include <iostream>

int main() {
    std::cout << "=== 控制流程 ===" << std::endl;

    int score = 85;

    if (score >= 90) {
        std::cout << "优秀" << std::endl;
    } else if (score >= 80) {
        std::cout << "良好" << std::endl;
    } else if (score >= 60) {
        std::cout << "及格" << std::endl;
    } else {
        std::cout << "不及格" << std::endl;
    }

    std::cout << "\n=== switch语句 ===" << std::endl;
    int day = 3;
    switch (day) {
        case 1:
            std::cout << "星期一" << std::endl;
            break;
        case 2:
            std::cout << "星期二" << std::endl;
            break;
        case 3:
            std::cout << "星期三" << std::endl;
            break;
        case 4:
            std::cout << "星期四" << std::endl;
            break;
        case 5:
            std::cout << "星期五" << std::endl;
            break;
        case 6:
        case 7:
            std::cout << "周末" << std::endl;
            break;
        default:
            std::cout << "无效的日期" << std::endl;
    }

    std::cout << "\n=== for循环 ===" << std::endl;
    for (int i = 1; i <= 5; i++) {
        std::cout << i << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== while循环 ===" << std::endl;
    int count = 0;
    while (count < 3) {
        std::cout << "count: " << count << std::endl;
        count++;
    }

    std::cout << "\n=== do-while循环 ===" << std::endl;
    int num = 0;
    do {
        std::cout << "num: " << num << std::endl;
        num++;
    } while (num < 2);

    std::cout << "\n=== 范围for循环 (C++11) ===" << std::endl;
    int arr[] = {1, 2, 3, 4, 5};
    for (int val : arr) {
        std::cout << val << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== break和continue ===" << std::endl;
    for (int i = 0; i < 10; i++) {
        if (i == 3) {
            continue;
        }
        if (i == 7) {
            break;
        }
        std::cout << i << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== goto语句 (不推荐使用) ===" << std::endl;
    int x = 0;
    start:
    if (x < 3) {
        std::cout << "x: " << x << std::endl;
        x++;
        goto start;
    }

    return 0;
}