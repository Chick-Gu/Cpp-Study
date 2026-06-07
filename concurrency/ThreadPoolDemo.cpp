#include <iostream>
#include <thread>
#include <vector>
#include <mutex>
#include <future>
#include <queue>
#include <functional>
#include <condition_variable>

class ThreadPool {
private:
    std::vector<std::thread> workers;
    std::queue<std::function<void()>> tasks;
    std::mutex queueMutex;
    std::condition_variable condition;
    bool stop;

public:
    ThreadPool(size_t threads) : stop(false) {
        for (size_t i = 0; i < threads; ++i) {
            workers.emplace_back([this] {
                while (true) {
                    std::function<void()> task;

                    {
                        std::unique_lock<std::mutex> lock(this->queueMutex);
                        this->condition.wait(lock, [this] {
                            return this->stop || !this->tasks.empty();
                        });

                        if (this->stop && this->tasks.empty()) {
                            return;
                        }

                        task = std::move(this->tasks.front());
                        this->tasks.pop();
                    }

                    task();
                }
            });
        }
    }

    template<class F, class... Args>
    auto enqueue(F&& f, Args&&... args)
        -> std::future<typename std::result_of<F(Args...)>::type> {
        using return_type = typename std::result_of<F(Args...)>::type;

        auto task = std::make_shared<std::packaged_task<return_type()>>(
            std::bind(std::forward<F>(f), std::forward<Args>(args)...)
        );

        std::future<return_type> res = task->get_future();
        {
            std::unique_lock<std::mutex> lock(queueMutex);

            if (stop) {
                throw std::runtime_error("enqueue on stopped ThreadPool");
            }

            tasks.emplace([task]() { (*task)(); });
        }

        condition.notify_one();
        return res;
    }

    ~ThreadPool() {
        {
            std::unique_lock<std::mutex> lock(queueMutex);
            stop = true;
        }

        condition.notify_all();

        for (std::thread& worker : workers) {
            worker.join();
        }
    }
};

int calculateSum(int start, int end) {
    int sum = 0;
    for (int i = start; i <= end; i++) {
        sum += i;
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    return sum;
}

void processTask(int taskId) {
    std::cout << "任务 " << taskId << " 开始处理，线程ID: "
              << std::this_thread::get_id() << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    std::cout << "任务 " << taskId << " 处理完成" << std::endl;
}

int main() {
    std::cout << "=== 线程池 ===" << std::endl;

    std::cout << "\n=== 创建线程池 ===" << std::endl;
    ThreadPool pool(4);
    std::cout << "线程池创建完成，包含4个工作线程" << std::endl;

    std::cout << "\n=== 提交任务到线程池 ===" << std::endl;
    std::vector<std::future<int>> results;

    for (int i = 0; i < 8; i++) {
        results.emplace_back(pool.enqueue(calculateSum, i * 10, (i + 1) * 10 - 1));
    }

    std::cout << "\n=== 获取任务结果 ===" << std::endl;
    for (size_t i = 0; i < results.size(); ++i) {
        int result = results[i].get();
        std::cout << "任务 " << i << " 结果: " << result << std::endl;
    }

    std::cout << "\n=== 提交无返回值任务 ===" << std::endl;
    std::vector<std::future<void>> voidResults;

    for (int i = 0; i < 5; i++) {
        voidResults.emplace_back(pool.enqueue(processTask, i));
    }

    for (auto& result : voidResults) {
        result.wait();
    }

    std::cout << "\n=== 线程池优势 ===" << std::endl;
    std::cout << "1. 减少线程创建和销毁的开销" << std::endl;
    std::cout << "2. 控制并发线程数量，避免资源耗尽" << std::endl;
    std::cout << "3. 提高任务处理效率" << std::endl;
    std::cout << "4. 统一管理线程生命周期" << std::endl;
    std::cout << "5. 支持任务队列和异步执行" << std::endl;

    std::cout << "\n=== 线程池应用场景 ===" << std::endl;
    std::cout << "1. Web服务器处理请求" << std::endl;
    std::cout << "2. 批量数据处理" << std::endl;
    std::cout << "3. 并行计算任务" << std::endl;
    std::cout << "4. 异步IO操作" << std::endl;
    std::cout << "5. 定时任务执行" << std::endl;

    std::cout << "\n=== 线程池配置建议 ===" << std::endl;
    unsigned int hardwareConcurrency = std::thread::hardware_concurrency();
    std::cout << "CPU核心数: " << hardwareConcurrency << std::endl;
    std::cout << "建议线程池大小: " << hardwareConcurrency * 2 << " (CPU密集型)" << std::endl;
    std::cout << "建议线程池大小: " << hardwareConcurrency * 4 + " (IO密集型)" << std::endl;

    return 0;
}