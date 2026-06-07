#include <iostream>
#include <string>
#include <thread>
#include <chrono>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2_32.h>
#pragma comment(lib, "ws2_32.lib")
#define CLOSE_SOCKET closesocket
#define SOCKET_ERROR_CODE SOCKET_ERROR
#define INVALID_SOCKET_CODE INVALID_SOCKET
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#define CLOSE_SOCKET close
#define SOCKET_ERROR_CODE -1
#define INVALID_SOCKET_CODE -1
typedef int SOCKET;
#endif

const int PORT = 8888;
const int BUFFER_SIZE = 1024;

void initializeWinsock() {
#ifdef _WIN32
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup失败" << std::endl;
        exit(1);
    }
#endif
}

void cleanupWinsock() {
#ifdef _WIN32
    WSACleanup();
#endif
}

void runServer() {
    std::cout << "=== Socket服务器 ===" << std::endl;

    initializeWinsock();

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == INVALID_SOCKET_CODE) {
        std::cerr << "创建socket失败" << std::endl;
        cleanupWinsock();
        return;
    }

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);

    if (bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR_CODE) {
        std::cerr << "绑定失败" << std::endl;
        CLOSE_SOCKET(serverSocket);
        cleanupWinsock();
        return;
    }

    if (listen(serverSocket, 5) == SOCKET_ERROR_CODE) {
        std::cerr << "监听失败" << std::endl;
        CLOSE_SOCKET(serverSocket);
        cleanupWinsock();
        return;
    }

    std::cout << "服务器启动，监听端口: " << PORT << std::endl;
    std::cout << "等待客户端连接..." << std::endl;

    sockaddr_in clientAddr;
    socklen_t clientAddrSize = sizeof(clientAddr);

    SOCKET clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddr, &clientAddrSize);
    if (clientSocket == INVALID_SOCKET_CODE) {
        std::cerr << "接受连接失败" << std::endl;
        CLOSE_SOCKET(serverSocket);
        cleanupWinsock();
        return;
    }

    std::cout << "客户端连接成功" << std::endl;

    char buffer[BUFFER_SIZE];
    int bytesReceived;

    while (true) {
        bytesReceived = recv(clientSocket, buffer, BUFFER_SIZE - 1, 0);
        if (bytesReceived <= 0) {
            std::cout << "客户端断开连接" << std::endl;
            break;
        }

        buffer[bytesReceived] = '\0';
        std::cout << "收到消息: " << buffer << std::endl;

        std::string response = "服务器回复: " + std::string(buffer);
        send(clientSocket, response.c_str(), response.length(), 0);

        if (std::string(buffer) == "bye") {
            std::cout << "客户端请求断开连接" << std::endl;
            break;
        }
    }

    CLOSE_SOCKET(clientSocket);
    CLOSE_SOCKET(serverSocket);
    cleanupWinsock();

    std::cout << "服务器关闭" << std::endl;
}

void runClient() {
    std::cout << "\n=== Socket客户端 ===" << std::endl;

    std::this_thread::sleep_for(std::chrono::seconds(1));

    initializeWinsock();

    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocket == INVALID_SOCKET_CODE) {
        std::cerr << "创建socket失败" << std::endl;
        cleanupWinsock();
        return;
    }

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(clientSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR_CODE) {
        std::cerr << "连接服务器失败" << std::endl;
        CLOSE_SOCKET(clientSocket);
        cleanupWinsock();
        return;
    }

    std::cout << "连接服务器成功" << std::endl;

    std::vector<std::string> messages = {
        "Hello, Server!",
        "How are you?",
        "This is C++ networking",
        "bye"
    };

    char buffer[BUFFER_SIZE];

    for (const auto& message : messages) {
        std::cout << "发送消息: " << message << std::endl;
        send(clientSocket, message.c_str(), message.length(), 0);

        int bytesReceived = recv(clientSocket, buffer, BUFFER_SIZE - 1, 0);
        if (bytesReceived > 0) {
            buffer[bytesReceived] = '\0';
            std::cout << "收到回复: " << buffer << std::endl;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    CLOSE_SOCKET(clientSocket);
    cleanupWinsock();

    std::cout << "客户端关闭" << std::endl;
}

int main() {
    std::cout << "=== Socket编程演示 ===" << std::endl;
    std::cout << "注意：此示例需要在同一台机器上运行服务器和客户端" << std::endl;
    std::cout << "或者分别在不同终端运行" << std::endl;

    std::cout << "\n选择模式:" << std::endl;
    std::cout << "1. 服务器模式" << std::endl;
    std::cout << "2. 客户端模式" << std::endl;
    std::cout << "3. 同时运行服务器和客户端" << std::endl;

    int choice;
    std::cout << "请输入选择 (1-3): ";
    std::cin >> choice;

    switch (choice) {
        case 1:
            runServer();
            break;
        case 2:
            runClient();
            break;
        case 3: {
            std::thread serverThread(runServer);
            std::this_thread::sleep_for(std::chrono::seconds(2));
            std::thread clientThread(runClient);

            serverThread.join();
            clientThread.join();
            break;
        }
        default:
            std::cout << "无效选择" << std::endl;
    }

    std::cout << "\n=== Socket编程要点 ===" << std::endl;
    std::cout << "1. 创建socket: socket()" << std::endl;
    std::cout << "2. 绑定地址: bind()" << std::endl;
    std::cout << "3. 监听连接: listen()" << std::endl;
    std::cout << "4. 接受连接: accept()" << std::endl;
    std::cout << "5. 发送数据: send()" << std::endl;
    std::cout << "6. 接收数据: recv()" << std::endl;
    std::cout << "7. 关闭socket: closesocket()/close()" << std::endl;

    std::cout << "\n=== 跨平台注意事项 ===" << std::endl;
    std::cout << "1. Windows需要初始化Winsock" << std::endl;
    std::cout << "2. 不同平台的socket类型定义不同" << std::endl;
    std::cout << "3. 关闭socket的函数不同" << std::endl;
    std::cout << "4. 错误处理方式不同" << std::endl;

    return 0;
}