#include <iostream>
#include <thread>
#include <mutex>
#include <atomic>
#include <chrono>

int counter = 0;
std::mutex counterMutex;

void incrementCounter() {
    for (int i = 0; i < 10000; i++) {
        std::lock_guard<std::mutex> lock(counterMutex);
        counter++;
    }
}

std::atomic<int> atomicCounter(0);

void incrementAtomicCounter() {
    for (int i = 0; i < 10000; i++) {
        atomicCounter++;
    }
}

class BankAccount {
private:
    int balance;
    std::mutex balanceMutex;

public:
    BankAccount(int initialBalance) : balance(initialBalance) {}

    void deposit(int amount) {
        std::lock_guard<std::mutex> lock(balanceMutex);
        balance += amount;
        std::cout << "存入 " << amount << "，余额: " << balance << std::endl;
    }

    void withdraw(int amount) {
        std::lock_guard<std::mutex> lock(balanceMutex);
        if (balance >= amount) {
            balance -= amount;
            std::cout << "取出 " << amount << "，余额: " << balance << std::endl;
        } else {
            std::cout << "余额不足，无法取出 " << amount << std::endl;
        }
    }

    int getBalance() const {
        std::lock_guard<std::mutex> lock(balanceMutex);
        return balance;
    }
};

void transferMoney(BankAccount& from, BankAccount& to, int amount) {
    std::lock(from.balanceMutex, to.balanceMutex);
    std::lock_guard<std::mutex> lock1(from.balanceMutex, std::adopt_lock);
    std::lock_guard<std::mutex> lock2(to.balanceMutex, std::adopt_lock);

    if (from.getBalance() >= amount) {
        from.withdraw(amount);
        to.deposit(amount);
        std::cout << "转账成功: " << amount << std::endl;
    } else {
        std::cout << "转账失败: 余额不足" << std::endl;
    }
}

std::mutex printMutex;

void safePrint(const std::string& message) {
    std::lock_guard<std::mutex> lock(printMutex);
    std::cout << message << std::endl;
}

void unsafePrint(const std::string& message) {
    std::cout << message << std::endl;
}

int main() {
    std::cout << "=== 同步机制 ===" << std::endl;

    std::cout << "\n=== 互斥锁 (mutex) ===" << std::endl;
    std::thread thread1(incrementCounter);
    std::thread thread2(incrementCounter);

    thread1.join();
    thread2.join();

    std::cout << "最终计数器值: " << counter << std::endl;

    std::cout << "\n=== 原子操作 (atomic) ===" << std::endl;
    std::thread atomicThread1(incrementAtomicCounter);
    std::thread atomicThread2(incrementAtomicCounter);

    atomicThread1.join();
    atomicThread2.join();

    std::cout << "原子计数器值: " << atomicCounter.load() << std::endl;

    std::cout << "\n=== 银行账户同步 ===" << std::endl;
    BankAccount account1(1000);
    BankAccount account2(500);

    std::thread depositThread1([&account1]() {
        for (int i = 0; i < 5; i++) {
            account1.deposit(100);
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
    });

    std::thread withdrawThread1([&account1]() {
        for (int i = 0; i < 5; i++) {
            account1.withdraw(50);
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
    });

    depositThread1.join();
    withdrawThread1.join();

    std::cout << "账户1最终余额: " << account1.getBalance() << std::endl;

    std::cout << "\n=== 多锁同步 ===" << std::endl;
    std::thread transferThread1([&account1, &account2]() {
        transferMoney(account1, account2, 200);
    });

    std::thread transferThread2([&account2, &account1]() {
        transferMoney(account2, account1, 100);
    });

    transferThread1.join();
    transferThread2.join();

    std::cout << "账户1余额: " << account1.getBalance() << std::endl;
    std::cout << "账户2余额: " << account2.getBalance() << std::endl;

    std::cout << "\n=== 线程安全打印 ===" << std::endl;
    std::vector<std::thread> safePrintThreads;
    for (int i = 0; i < 5; i++) {
        safePrintThreads.emplace_back([i]() {
            for (int j = 0; j < 3; j++) {
                safePrint("线程 " + std::to_string(i) + ": 消息 " + std::to_string(j));
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
            }
        });
    }

    for (auto& t : safePrintThreads) {
        t.join();
    }

    std::cout << "\n=== 原子操作比较 ===" << std::endl;
    std::atomic<int> atomicValue(0);

    auto atomicIncrement = [&atomicValue]() {
        for (int i = 0; i < 1000; i++) {
            atomicValue.fetch_add(1, std::memory_order_relaxed);
        }
    };

    std::thread atomicIncThread1(atomicIncrement);
    std::thread atomicIncThread2(atomicIncrement);

    atomicIncThread1.join();
    atomicIncThread2.join();

    std::cout << "原子操作结果: " << atomicValue.load() << std::endl;

    std::cout << "\n=== 同步机制总结 ===" << std::endl;
    std::cout << "1. mutex: 互斥锁，确保同一时间只有一个线程访问" << std::endl;
    std::cout << "2. lock_guard: RAII风格的锁管理，自动释放锁" << std::endl;
    std::cout << "3. atomic: 原子操作，无锁编程，性能更高" << std::endl;
    std::cout << "4. unique_lock: 更灵活的锁管理，支持手动锁定" << std::endl;
    std::cout << "5. shared_mutex: 读写锁，支持多读单写" << std::endl;

    std::cout << "\n=== 同步机制选择建议 ===" << std::endl;
    std::cout << "1. 简单计数器: 使用atomic" << std::endl;
    std::cout << "2. 复杂数据结构: 使用mutex" << std::endl;
    std::cout << "3. 读多写少: 使用shared_mutex" << std::endl;
    std::cout << "4. 需要超时: 使用unique_lock" << std::endl;

    return 0;
}