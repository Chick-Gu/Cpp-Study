#include <iostream>
#include <queue>
#include <stack>
#include <deque>

int main() {
    std::cout << "=== 队列和栈 ===" << std::endl;

    std::cout << "\n=== queue (FIFO队列) ===" << std::endl;
    std::queue<int> q;

    q.push(1);
    q.push(2);
    q.push(3);
    q.push(4);
    q.push(5);

    std::cout << "队列大小: " << q.size() << std::endl;
    std::cout << "队首元素: " << q.front() << std::endl;
    std::cout << "队尾元素: " << q.back() << std::endl;

    std::cout << "出队顺序: ";
    while (!q.empty()) {
        std::cout << q.front() << " ";
        q.pop();
    }
    std::cout << std::endl;

    std::cout << "\n=== priority_queue (优先级队列) ===" << std::endl;
    std::priority_queue<int> pq;

    pq.push(5);
    pq.push(1);
    pq.push(8);
    pq.push(3);
    pq.push(6);

    std::cout << "优先级队列大小: " << pq.size() << std::endl;
    std::cout << "出队顺序 (最大优先): ";
    while (!pq.empty()) {
        std::cout << pq.top() << " ";
        pq.pop();
    }
    std::cout << std::endl;

    std::cout << "\n=== 最小优先级队列 ===" << std::endl;
    std::priority_queue<int, std::vector<int>, std::greater<int>> minPq;

    minPq.push(5);
    minPq.push(1);
    minPq.push(8);
    minPq.push(3);
    minPq.push(6);

    std::cout << "出队顺序 (最小优先): ";
    while (!minPq.empty()) {
        std::cout << minPq.top() << " ";
        minPq.pop();
    }
    std::cout << std::endl;

    std::cout << "\n=== deque (双端队列) ===" << std::endl;
    std::deque<int> dq;

    dq.push_back(1);
    dq.push_back(2);
    dq.push_front(0);
    dq.push_back(3);

    std::cout << "deque: ";
    for (int val : dq) {
        std::cout << val << " ";
    }
    std::cout << std::endl;

    std::cout << "大小: " << dq.size() << std::endl;
    std::cout << "第一个元素: " << dq.front() << std::endl;
    std::cout << "最后一个元素: " << dq.back() << std::endl;
    std::cout << "访问索引2: " << dq[2] << std::endl;

    dq.pop_front();
    dq.pop_back();

    std::cout << "pop_front和pop_back后: ";
    for (int val : dq) {
        std::cout << val << " ";
    }
    std::cout << std::endl;

    dq.insert(dq.begin() + 1, 100);
    std::cout << "insert后: ";
    for (int val : dq) {
        std::cout << val << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== stack (LIFO栈) ===" << std::endl;
    std::stack<int> st;

    st.push(1);
    st.push(2);
    st.push(3);
    st.push(4);
    st.push(5);

    std::cout << "栈大小: " << st.size() << std::endl;
    std::cout << "栈顶元素: " << st.top() << std::endl;

    std::cout << "出栈顺序: ";
    while (!st.empty()) {
        std::cout << st.top() << " ";
        st.pop();
    }
    std::cout << std::endl;

    std::cout << "\n=== 栈应用：括号匹配 ===" << std::endl;
    std::string expression = "{[()]}";
    std::stack<char> bracketStack;
    bool balanced = true;

    for (char ch : expression) {
        if (ch == '{' || ch == '[' || ch == '(') {
            bracketStack.push(ch);
        } else if (ch == '}' || ch == ']' || ch == ')') {
            if (bracketStack.empty()) {
                balanced = false;
                break;
            }
            char top = bracketStack.top();
            bracketStack.pop();

            if ((ch == '}' && top != '{') ||
                (ch == ']' && top != '[') ||
                (ch == ')' && top != '(')) {
                balanced = false;
                break;
            }
        }
    }

    if (balanced && bracketStack.empty()) {
        std::cout << "括号匹配: " << expression << " ✓" << std::endl;
    } else {
        std::cout << "括号不匹配: " << expression << " ✗" << std::endl;
    }

    std::cout << "\n=== 队列应用：任务调度 ===" << std::endl;
    std::queue<std::string> taskQueue;

    taskQueue.push("任务1");
    taskQueue.push("任务2");
    taskQueue.push("任务3");

    std::cout << "执行任务:" << std::endl;
    int taskNum = 1;
    while (!taskQueue.empty()) {
        std::cout << "正在执行: " << taskQueue.front() << std::endl;
        taskQueue.pop();
        taskNum++;
    }

    return 0;
}