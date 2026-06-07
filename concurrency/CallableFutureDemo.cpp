#include <iostream>
#include <future>
#include <thread>
#include <chrono>
#include <vector>

int longRunningTask(int milliseconds) {
    std::cout << "任务开始，需要 " << milliseconds << " 毫秒" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
    std::cout << "任务完成" << std::endl;
    return milliseconds * 2;
}

std::string asyncTask(const std::string& message) {
    std::cout << "异步任务开始: " << message << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    return "处理完成: " + message;
}

void voidTask() {
    std::cout << "无返回值任务执行中..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
    std::cout << "无返回值任务完成" << std::endl;
}

int main() {
    std::cout << "=== Callable和Future ===" << std::endl;

    std::cout << "\n=== std::async 基本用法 ===" << std::endl;
    std::future<int> future1 = std::async(std::launch::async, longRunningTask, 1000);

    std::cout << "主线程继续执行..." << std::endl;

    int result1 = future1.get();
    std::cout << "任务结果: " << result1 << std::endl;

    std::cout << "\n=== 多个异步任务 ===" << std::endl;
    std::vector<std::future<int>> futures;

    for (int i = 0; i < 5; i++) {
        futures.push_back(std::async(std::launch::async, longRunningTask, (i + 1) * 200));
    }

    std::cout << "等待所有任务完成..." << std::endl;

    for (size_t i = 0; i < futures.size(); i++) {
        int result = futures[i].get();
        std::cout << "任务 " << i << " 结果: " << result << std::endl;
    }

    std::cout << "\n=== std::packaged_task ===" << std::endl;
    std::packaged_task<int(int)> task(longRunningTask);
    std::future<int> taskFuture = task.get_future();

    std::thread taskThread(std::move(task), 800);
    taskThread.detach();

    int taskResult = taskFuture.get();
    std::cout << "packaged_task结果: " << taskResult << std::endl;

    std::cout << "\n=== std::promise ===" << std::endl;
    std::promise<std::string> promise;
    std::future<std::string> promiseFuture = promise.get_future();

    std::thread promiseThread([&promise]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(400));
        promise.set_value("Promise设置的结果");
    });

    std::string promiseResult = promiseFuture.get();
    std::cout << "Promise结果: " << promiseResult << std::endl;

    promiseThread.join();

    std::cout << "\n=== Future状态检查 ===" << std::endl;
    std::future<int> statusFuture = std::async(std::launch::async, longRunningTask, 600);

    while (statusFuture.wait_for(std::chrono::milliseconds(100)) != std::future_status::ready) {
        std::cout << "任务仍在执行..." << std::endl;
    }

    std::cout << "任务已完成" << std::endl;
    int statusResult = statusFuture.get();
    std::cout << "状态检查结果: " << statusResult << std::endl;

    std::cout << "\n=== 超时等待 ===" << std::endl;
    std::future<int> timeoutFuture = std::async(std::launch::async, longRunningTask, 2000);

    auto status = timeoutFuture.wait_for(std::chrono::milliseconds(500));
    if (status == std::future_status::timeout) {
        std::cout << "等待超时，任务仍在执行" << std::endl;
    }

    timeoutFuture.wait();
    std::cout << "任务最终完成" << std::endl;

    std::cout << "\n=== 异常处理 ===" << std::endl;
    auto throwingTask = []() -> int {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        throw std::runtime_error("任务执行出错");
        return 42;
    };

    std::future<int> exceptionFuture = std::async(std::launch::async, throwingTask);

    try {
        int exceptionResult = exceptionFuture.get();
        std::cout << "异常结果: " << exceptionResult << std::endl;
    } catch (const std::exception& e) {
        std::cout << "捕获异常: " << e.what() << std::endl;
    }

    std::cout << "\n=== shared_future ===" << std::endl;
    std::future<std::string> sharedBaseFuture = std::async(std::launch::async, asyncTask, "共享数据");
    std::shared_future<std::string> sharedFuture = sharedBaseFuture.share();

    std::thread sharedThread1([&sharedFuture]() {
        std::string result = sharedFuture.get();
        std::cout << "线程1获取结果: " << result << std::endl;
    });

    std::thread sharedThread2([&sharedFuture]() {
        std::string result = sharedFuture.get();
        std::cout << "线程2获取结果: " << result << std::endl;
    });

    sharedThread1.join();
    sharedThread2.join();

    std::cout << "\n=== Callable和Future总结 ===" << std::endl;
    std::cout << "1. std::async: 异步执行任务，返回future" << std::endl;
    std::cout << "2. std::packaged_task: 包装可调用对象，可在线程间传递" << std::endl;
    std::cout << "3. std::promise: 设置值或异常，与future配对使用" << std::endl;
    std::cout << "4. std::future: 获取异步任务结果" << std::endl;
    std::cout << "5. std::shared_future: 多个线程共享同一个future" << std::endl;

    std::cout << "\n=== 使用场景 ===" << std::endl;
    std::cout << "1. 并行计算: 分解任务，并行执行" << std::endl;
    std::cout << "2. 异步IO: 不阻塞主线程" << std::endl;
    std::cout << "3. 任务调度: 延迟执行任务" << std::endl;
    std::cout << "4. 结果获取: 安全地获取异步结果" << std::endl;

    return 0;
}