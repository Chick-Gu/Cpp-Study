# 高级语法模块 (Advanced Syntax)

## 模块概述

本文件夹涵盖C++高级语法特性，这些特性是编写高效、优雅C++代码的关键。从模板编程到Lambda表达式，从STL算法到枚举类型，这些高级特性可以显著提升代码的表达能力和运行效率。

## 核心知识点详解

### 1. 模板编程 (Templates)
- **函数模板**：通用函数定义，支持多种类型
- **类模板**：通用类定义
- **模板特化**：为特定类型提供特殊实现
- **偏特化**：部分特化模板参数
- **变参模板**：处理可变数量的模板参数
- **SFINAE**：Substitution Failure Is Not An Error
- **constexpr模板**：编译时计算

### 2. Lambda表达式
- **语法结构**：[capture](parameters) mutable -> return_type { body }
- **捕获列表**：
  - []：空捕获
  - [=]：值捕获
  - [&]：引用捕获
  - [this]：捕获当前对象
  - [x, &y]：混合捕获
- **mutable关键字**：允许修改值捕获的变量
- **Lambda与STL算法**：作为谓词或函数对象使用
- **泛型Lambda**：auto参数（C++14）

### 3. STL算法库
- **非修改性算法**：for_each、find、count、search
- **修改性算法**：copy、transform、replace、fill
- **排序算法**：sort、stable_sort、partial_sort
- **数值算法**：accumulate、inner_product、partial_sum
- **集合算法**：set_union、set_intersection、set_difference
- **排列算法**：next_permutation、prev_permutation

### 4. 枚举类型
- **传统枚举**：enum，底层类型为int
- **强类型枚举**：enum class，类型安全
- **指定底层类型**：enum class E : unsigned int { ... }
- **枚举值转换**：static_cast进行类型转换

## 文件详细说明

| 文件 | 核心内容 | 学习要点 |
|------|----------|----------|
| **GenericsDemo.cpp** | 函数模板、类模板、模板特化、变参模板、SFINAE | 理解模板的编译机制，掌握模板元编程基础 |
| **LambdaDemo.cpp** | Lambda表达式语法、捕获列表、mutable、泛型Lambda | 掌握Lambda的各种使用场景，配合STL算法使用 |
| **StreamDemo.cpp** | STL算法库、排序、查找、遍历、变换、聚合 | 熟悉常用算法，理解算法复杂度 |
| **EnumDemo.cpp** | 传统枚举、强类型枚举、枚举转换 | 理解强类型枚举的优势，正确进行类型转换 |

## 学习路径

```
1. EnumDemo.cpp      → 枚举类型基础
       ↓
2. LambdaDemo.cpp    → Lambda表达式
       ↓
3. StreamDemo.cpp    → STL算法库
       ↓
4. GenericsDemo.cpp  → 模板编程进阶
```

## 学习目标

完成本模块学习后，您将能够：
- ✅ 使用模板编写通用代码
- ✅ 理解模板特化和偏特化
- ✅ 编写Lambda表达式
- ✅ 熟练使用STL算法
- ✅ 正确使用枚举类型

## 实践建议

1. **模板调试**：模板错误信息较复杂，需要耐心分析
2. **算法选择**：根据需求选择合适的算法
3. **Lambda简化**：使用Lambda简化代码，提高可读性
4. **类型安全**：优先使用enum class而非传统enum

---

*建议配合项目根目录的README.md进行系统性学习*
