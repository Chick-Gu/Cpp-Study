#include <iostream>
#include <future>
#include <thread>
#include <chrono>
#include <functional>

int main() {
    std::cout << "=== 异步任务链式调用 ===" << std::endl;

    std::cout << "\n=== 基本异步任务 ===" << std::endl;
    auto task1 = []() {
        std::cout << "任务1开始" << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        std::cout << "任务1完成" << std::endl;
        return 42;
    };

    std::future<int> future1 = std::async(std::launch::async, task1);
    int result1 = future1.get();
    std::cout << "任务1结果: " << result1 << std::endl;

    std::cout << "\n=== then回调 (模拟) ===" << std::endl;
    auto task2 = [](int value) {
        std::cout << "任务2接收值: " << value << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
        return value * 2;
    };

    std::future<int> future2 = std::async(std::launch::async, task2, result1);
    int result2 = future2.get();
    std::cout << "任务2结果: " << result2 << std::endl;

    std::cout << "\n=== 异常处理 ===" << std::endl;
    auto failingTask = []() {
        std::cout << "失败任务开始" << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        throw std::runtime_error("任务执行失败");
        return 0;
    };

    std::future<int> failingFuture = std::async(std::launch::async, failingTask);

    try {
        int failingResult = failingFuture.get();
        std::cout << "失败任务结果: " << failingResult << std::endl;
    } catch (const std::exception& e) {
        std::cout << "捕获异常: " << e.what() << std::endl;
    }

    std::cout << "\n=== 多任务并行 ===" << std::endl;
    auto parallelTask1 = []() {
        std::cout << "并行任务1" << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(400));
        return 100;
    };

    auto parallelTask2 = []() {
        std::cout << "并行任务2" << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(600));
        return 200;
    };

    auto parallelTask3 = []() {
        std::cout << "并行任务3" << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
        return 300;
    };

    auto start = std::chrono::high_resolution_clock::now();

    std::future<int> pFuture1 = std::async(std::launch::async, parallelTask1);
    std::future<int> pFuture2 = std::async(std::launch::async, parallelTask2);
    std::future<int> pFuture3 = std::async(std::launch::async, parallelTask3);

    int pResult1 = pFuture1.get();
    int pResult2 = pFuture2.get();
    int pResult3 = pFuture3.get();

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << "并行任务结果: " << pResult1 << ", " << pResult2 << ", " << pResult3 << std::endl;
    std::cout << "总耗时: " << duration.count() << " 毫秒" << std::endl;

    std::cout << "\n=== 任务组合 ===" << std::endl;
    auto combinedTask = [](int a, int b, int c) {
        std::cout << "组合任务: " << a << " + " << b << " + " << c << std::endl;
        return a + b + c;
    };

    int combinedResult = combinedTask(pResult1, pResult2, pResult3);
    std::cout << "组合结果: " << combinedResult << std::endl;

    std::cout << "\n=== 超时控制 ===" << std::endl;
    auto timeoutTask = []() {
        std::cout << "超时任务开始" << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        std::cout << "超时任务完成" << std::endl;
        return 999;
    };

    std::future<int> timeoutFuture = std::async(std::launch::async, timeoutTask);

    auto status = timeoutFuture.wait_for(std::chrono::milliseconds(500));
    if (status == std::future_status::timeout) {
        std::cout << "任务超时，但仍在后台执行" << std::endl;
    }

    timeoutFuture.wait();
    int timeoutResult = timeoutFuture.get();
    std::cout << "超时任务最终结果: " << timeoutResult << std::endl;

    std::cout << "\n=== 异步编程模式 ===" << std::endl;
    std::cout << "1. Fire-and-Forget: 启动任务，不等待结果" << std::endl;
    std::cout << "2. Async-Await: 异步执行，等待结果" << std::endl;
    std::cout << "3. Parallel Execution: 并行执行多个任务" << std::endl;
    std::cout << "4. Task Chaining: 任务链式调用" << std::endl;
    std::cout << "5. Exception Handling: 异常传播和处理" << std::endl;

    std::cout << "\n=== 性能优化建议 ===" << std::endl;
    std::cout << "1. 合理使用std::launch::async和std::launch::deferred" << std::endl;
    std::cout << "2. 避免过多异步任务导致线程竞争" << std::endl;
    std::cout << "3. 使用超时机制防止任务阻塞" << std::endl;
    std::cout << "4. 合理处理异常，避免资源泄漏" << std::endl;
    std::cout << "5. 考虑使用线程池管理异步任务" << std::endl;

    return 0;
}