# 并发编程模块 (Concurrency)

## 模块概述

本文件夹涵盖C++并发编程的核心知识，包括线程创建与管理、同步机制、线程池、异步任务等。并发编程是现代高性能应用的重要组成部分，能够充分利用多核处理器的计算能力。

## 核心知识点详解

### 1. 线程基础
- **std::thread**：线程类，用于创建和管理线程
- **线程创建**：传递函数或可调用对象
- **线程标识**：std::thread::id
- **线程休眠**：std::this_thread::sleep_for()
- **线程等待**：join()等待线程完成
- **线程分离**：detach()分离线程

### 2. 同步机制
- **互斥锁**：std::mutex、std::recursive_mutex、std::timed_mutex
- **锁守卫**：std::lock_guard、std::unique_lock
- **条件变量**：std::condition_variable，用于线程间通信
- **原子操作**：std::atomic，无锁编程
- **死锁避免**：锁的顺序、std::lock()、RAII

### 3. 异步任务
- **std::future**：获取异步操作的结果
- **std::promise**：设置异步操作的结果
- **std::async**：异步执行函数
- **std::packaged_task**：包装可调用对象

### 4. 线程池
- 预先创建一组线程
- 任务队列管理
- 线程复用，减少创建开销
- 提高并发性能

## 文件详细说明

| 文件 | 核心内容 | 学习要点 |
|------|----------|----------|
| **ThreadDemo.cpp** | std::thread创建与管理、线程标识、线程休眠 | 掌握线程的基本操作 |
| **SynchronizationDemo.cpp** | 互斥锁、条件变量、原子操作、死锁避免 | 理解线程同步的原理 |
| **CallableFutureDemo.cpp** | std::future、std::promise、std::async | 掌握异步任务的使用 |
| **CompletableFutureDemo.cpp** | 异步任务链、组合异步操作 | 理解异步编程模式 |
| **ThreadPoolDemo.cpp** | 线程池实现、任务队列 | 掌握线程池的设计与使用 |

## 学习路径

```
1. ThreadDemo.cpp           → 线程基础
       ↓
2. SynchronizationDemo.cpp  → 同步机制
       ↓
3. CallableFutureDemo.cpp   → 异步任务
       ↓
4. CompletableFutureDemo.cpp → 异步任务组合
       ↓
5. ThreadPoolDemo.cpp       → 线程池
```

## 学习目标

完成本模块学习后，您将能够：
- ✅ 创建和管理线程
- ✅ 使用互斥锁保护共享数据
- ✅ 使用条件变量进行线程通信
- ✅ 编写异步任务
- ✅ 实现和使用线程池

## 实践建议

1. **线程安全**：注意共享数据的访问保护
2. **死锁检测**：避免循环等待锁
3. **性能考量**：线程创建开销大，使用线程池复用
4. **调试技巧**：使用线程安全的日志输出

---

*建议配合项目根目录的README.md进行系统性学习*
