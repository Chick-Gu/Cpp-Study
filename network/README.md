# 网络编程模块 (Network Programming)

## 模块概述

本文件夹涵盖C++网络编程的基础知识，主要讲解Socket编程。网络编程是实现分布式系统、客户端-服务器架构的核心技术。

## 核心知识点详解

### 1. Socket基础
- **Socket类型**：
  - SOCK_STREAM：面向连接的TCP套接字
  - SOCK_DGRAM：无连接的UDP套接字
- **协议族**：AF_INET（IPv4）、AF_INET6（IPv6）
- **字节序转换**：htons()、htonl()、ntohs()、ntohl()

### 2. TCP编程
- **服务器端流程**：
  1. socket()创建套接字
  2. bind()绑定地址和端口
  3. listen()监听连接
  4. accept()接受连接
  5. read()/write()数据交互
  6. close()关闭连接
- **客户端流程**：
  1. socket()创建套接字
  2. connect()连接服务器
  3. read()/write()数据交互
  4. close()关闭连接

### 3. UDP编程
- **无连接通信**
- **sendto()/recvfrom()**：发送和接收数据报
- **不需要建立连接**

### 4. 地址结构
- **sockaddr_in**：IPv4地址结构
- **sockaddr_in6**：IPv6地址结构
- **inet_addr()/inet_ntoa()**：IP地址转换

## 文件详细说明

| 文件 | 核心内容 | 学习要点 |
|------|----------|----------|
| **SocketDemo.cpp** | TCP服务器、TCP客户端、UDP通信、字节序转换 | 掌握Socket编程的基本流程 |

## 学习路径

```
1. SocketDemo.cpp → Socket编程基础（TCP/UDP）
```

## 学习目标

完成本模块学习后，您将能够：
- ✅ 创建TCP服务器和客户端
- ✅ 实现UDP通信
- ✅ 处理网络字节序转换
- ✅ 理解客户端-服务器架构

## 实践建议

1. **端口选择**：避免使用知名端口（1-1023）
2. **错误处理**：网络操作可能失败，需要检查返回值
3. **并发处理**：使用多线程或异步IO处理多个连接
4. **防火墙配置**：确保测试端口未被防火墙阻止

---

*建议配合项目根目录的README.md进行系统性学习*
