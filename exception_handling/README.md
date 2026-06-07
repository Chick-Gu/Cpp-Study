# 异常处理模块 (Exception Handling)

## 模块概述

本文件夹涵盖C++异常处理机制，包括try-catch语句、标准异常类型、自定义异常以及RAII资源管理技术。良好的异常处理是编写健壮软件的关键。

## 核心知识点详解

### 1. 异常处理基础
- **try块**：包含可能抛出异常的代码
- **catch块**：捕获并处理异常
- **throw语句**：抛出异常
- **异常类型**：可以是任意类型，但通常使用异常类
- **栈展开**：异常抛出时，自动销毁栈上的局部对象

### 2. 标准异常类型
- **std::exception**：所有标准异常的基类
- **std::runtime_error**：运行时错误
- **std::logic_error**：逻辑错误
- **std::out_of_range**：越界访问
- **std::invalid_argument**：无效参数
- **std::bad_alloc**：内存分配失败

### 3. 自定义异常
- 继承自std::exception或其派生类
- 重写what()方法返回错误信息
- 可以添加自定义成员变量存储错误详情

### 4. RAII资源管理
- **RAII**：Resource Acquisition Is Initialization
- 在构造函数中获取资源
- 在析构函数中释放资源
- 确保资源在异常发生时也能正确释放
- 智能指针是RAII的典型应用

### 5. noexcept关键字
- 声明函数不会抛出异常
- noexcept(true)：函数不会抛出异常
- noexcept(false)：函数可能抛出异常
- noexcept：等价于noexcept(true)

## 文件详细说明

| 文件 | 核心内容 | 学习要点 |
|------|----------|----------|
| **ExceptionDemo.cpp** | try-catch语句、throw抛出异常、标准异常类型 | 掌握异常处理的基本语法 |
| **ExceptionDetailsDemo.cpp** | 自定义异常类、异常层次结构、noexcept、RAII | 理解RAII资源管理模式 |

## 学习路径

```
1. ExceptionDemo.cpp        → 异常处理基础
       ↓
2. ExceptionDetailsDemo.cpp → 自定义异常与RAII
```

## 学习目标

完成本模块学习后，您将能够：
- ✅ 使用try-catch处理异常
- ✅ 抛出标准异常
- ✅ 创建自定义异常类
- ✅ 理解并应用RAII原则
- ✅ 使用noexcept声明

## 实践建议

1. **异常粒度**：合理划分异常处理的粒度
2. **资源管理**：使用RAII确保资源正确释放
3. **异常安全**：确保异常发生时程序处于有效状态
4. **异常类型**：使用标准异常类型或自定义异常

---

*建议配合项目根目录的README.md进行系统性学习*
