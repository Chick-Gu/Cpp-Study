# 基础语法模块 (Basic Syntax)

## 模块概述

本文件夹是C++学习的起点，包含了C++语言最基础、最核心的语法知识。掌握这些内容是学习后续高级特性的基石。本模块涵盖7个核心文件，从变量声明到函数指针，从控制流程到预处理指令，全面覆盖C++编程的基础知识。

## 核心知识点

### 1. 变量与数据类型
- **基本数据类型**：int（整型）、float（单精度浮点）、double（双精度浮点）、char（字符）、bool（布尔）
- **类型修饰符**：short、long、long long、unsigned、signed
- **变量作用域**：全局变量、局部变量、静态变量
- **变量生命周期**：自动存储期、静态存储期、动态存储期

### 2. 运算符系统
- **算术运算符**：+、-、*、/、%（取模）
- **关系运算符**：==、!=、<、>、<=、>=
- **逻辑运算符**：&&（短路与）、||（短路或）、!（非）
- **位运算符**：&、|、^、~、<<、>>
- **赋值运算符**：=、+=、-=、*=、/=、%=
- **三元运算符**：condition ? expr1 : expr2

### 3. 控制流程
- **条件判断**：if-else、if-else if-else嵌套
- **分支选择**：switch-case（支持int、char、enum、string(C++11)）
- **循环结构**：for、while、do-while
- **跳转语句**：break（跳出循环）、continue（跳过当前迭代）、return（返回）

### 4. 字符串处理
- **C风格字符串**：char数组、C标准库函数（strlen、strcpy、strcat、strcmp）
- **C++字符串**：std::string类及其成员函数
- **字符串操作**：拼接、查找、替换、比较、子串提取、迭代

### 5. 类型转换
- **隐式转换**：编译器自动完成的类型转换
- **显式转换**：
  - static_cast：基本类型转换、向上/向下转换
  - dynamic_cast：多态类型安全转换
  - reinterpret_cast：低级位操作转换
  - const_cast：移除const属性

### 6. 常量与预处理
- **const**：运行时常量
- **constexpr**：编译时常量（C++11）
- **enum/enum class**：枚举类型
- **typedef/using**：类型别名
- **预处理指令**：#include、#define、#ifdef、#ifndef、#endif
- **auto/decltype**：类型推导（C++11）
- **nullptr**：空指针常量（C++11）

### 7. 函数与指针
- **函数基础**：声明、定义、调用、返回值
- **函数重载**：同名不同参
- **内联函数**：inline关键字
- **函数指针**：指向函数的指针
- **引用**：变量别名
- **指针操作**：解引用、地址获取、指针算术
- **智能指针**：std::unique_ptr、std::shared_ptr、std::weak_ptr
- **Lambda表达式**：匿名函数（C++11）
- **可变参数模板**：处理可变数量参数

## 文件详细说明

| 文件 | 核心内容 | 学习要点 |
|------|----------|----------|
| **Variables.cpp** | 变量声明与定义、数据类型、作用域和生命周期 | 理解栈内存与堆内存的区别，掌握不同数据类型的取值范围 |
| **ControlFlow.cpp** | if-else、switch-case、for/while/do-while循环 | 掌握循环效率优化，理解switch-case的跳转表原理 |
| **OperatorsDemo.cpp** | 算术、关系、逻辑、位运算符、赋值运算符、三元运算符 | 注意运算符优先级和结合性，位运算的实际应用场景 |
| **StringOperations.cpp** | C风格字符串、std::string类、字符串操作 | 掌握std::string的常用方法，避免C字符串的安全问题 |
| **TypeConversion.cpp** | 隐式转换、四种显式转换方式 | 理解每种转换的适用场景和安全性 |
| **ConstantsAndPreprocessor.cpp** | const/constexpr、enum、typedef、预处理指令 | 掌握编译时常量与运行时常量的区别 |
| **FunctionsAndPointers.cpp** | 函数重载、内联函数、函数指针、引用、智能指针、Lambda | 深入理解指针与引用的区别，智能指针的内存管理机制 |

## 学习路径

```
1. Variables.cpp        → 变量和数据类型基础
       ↓
2. OperatorsDemo.cpp    → 运算符系统
       ↓
3. ControlFlow.cpp      → 控制流程语句
       ↓
4. StringOperations.cpp → 字符串处理
       ↓
5. TypeConversion.cpp   → 类型转换
       ↓
6. ConstantsAndPreprocessor.cpp → 常量与预处理
       ↓
7. FunctionsAndPointers.cpp     → 函数与指针进阶
```

## 学习目标

完成本模块学习后，您将能够：
- ✅ 熟练声明和使用各种类型的变量
- ✅ 运用各种运算符进行数据运算
- ✅ 编写复杂的控制流程逻辑
- ✅ 处理字符串数据
- ✅ 正确进行类型转换
- ✅ 使用预处理指令组织代码
- ✅ 理解指针和引用的概念并正确使用

## 实践建议

1. **代码练习**：每个示例文件都包含main函数，可以直接编译运行
2. **调试观察**：使用调试器观察变量值的变化
3. **对比学习**：比较C风格和C++风格的实现差异
4. **性能思考**：思考不同实现方式的性能差异
5. **常见错误**：注意数组越界、空指针解引用等常见问题

---

*建议配合项目根目录的README.md进行系统性学习*
