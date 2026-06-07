#include <iostream>
#include <thread>
#include <vector>
#include <mutex>
#include <chrono>

void printNumbers(int start, int end) {
    for (int i = start; i <= end; i++) {
        std::cout << "线程 " << std::this_thread::get_id() << ": " << i << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void printMessage(const std::string& message, int times) {
    for (int i = 0; i < times; i++) {
        std::cout << "线程 " << std::this_thread::get_id() << ": " << message << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }
}

class Worker {
private:
    std::string name;

public:
    Worker(const std::string& n) : name(n) {}

    void operator()() {
        for (int i = 0; i < 3; i++) {
            std::cout << name << " 正在工作... " << i + 1 << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
        }
    }
};

int main() {
    std::cout << "=== 多线程基础 ===" << std::endl;

    std::cout << "\n=== 创建线程 ===" << std::endl;
    std::cout << "主线程ID: " << std::this_thread::get_id() << std::endl;

    std::thread thread1(printNumbers, 1, 5);
    std::thread thread2(printNumbers, 6, 10);

    std::cout << "线程1 ID: " << thread1.get_id() << std::endl;
    std::cout << "线程2 ID: " << thread2.get_id() << std::endl;

    thread1.join();
    thread2.join();

    std::cout << "\n=== 使用Lambda创建线程 ===" << std::endl;
    std::thread lambdaThread([]() {
        for (int i = 0; i < 3; i++) {
            std::cout << "Lambda线程: " << i << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    });

    lambdaThread.join();

    std::cout << "\n=== 使用函数对象创建线程 ===" << std::endl;
    Worker worker1("工人A");
    Worker worker2("工人B");

    std::thread workerThread1(worker1);
    std::thread workerThread2(worker2);

    workerThread1.join();
    workerThread2.join();

    std::cout << "\n=== 线程参数传递 ===" << std::endl;
    std::thread paramThread(printMessage, "Hello from thread", 3);
    paramThread.join();

    std::cout << "\n=== 多线程并发 ===" << std::endl;
    std::vector<std::thread> threads;

    for (int i = 0; i < 5; i++) {
        threads.emplace_back([i]() {
            for (int j = 0; j < 2; j++) {
                std::cout << "线程 " << i << ": 任务 " << j << std::endl;
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
            }
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\n=== 线程分离 ===" << std::endl;
    std::thread detachedThread([]() {
        for (int i = 0; i < 3; i++) {
            std::cout << "分离线程: " << i << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    });

    detachedThread.detach();
    std::cout << "主线程继续执行..." << std::endl;

    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    std::cout << "\n=== 线程休眠 ===" << std::endl;
    std::cout << "开始休眠2秒..." << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(2));
    std::cout << "休眠结束" << std::endl;

    std::cout << "\n=== 获取硬件并发数 ===" << std::endl;
    unsigned int hardwareConcurrency = std::thread::hardware_concurrency();
    std::cout << "硬件并发线程数: " << hardwareConcurrency << std::endl;

    std::cout << "\n=== 线程管理 ===" << std::endl;
    std::cout << "1. join(): 等待线程完成" << std::endl;
    std::cout << "2. detach(): 分离线程，独立运行" << std::endl;
    std::cout << "3. get_id(): 获取线程ID" << std::endl;
    std::cout << "4. sleep_for(): 线程休眠指定时间" << std::endl;
    std::cout << "5. hardware_concurrency(): 获取硬件并发数" << std::endl;

    std::cout << "\n=== 线程注意事项 ===" << std::endl;
    std::cout << "1. 确保线程正确join或detach" << std::endl;
    std::cout << "2. 注意线程安全问题，使用互斥锁保护共享数据" << std::endl;
    std::cout << "3. 避免死锁，合理设计锁的获取顺序" << std::endl;
    std::cout << "4. 考虑线程数量，避免过多线程导致性能下降" << std::endl;

    return 0;
}