#include <queue>
#include <stack>
#include <mutex>
#include <thread>
#include <vector>
#include <string>
#include <iostream>
#include <chrono>
#include <atomic>

template <typename T>
class ThreadSafeQueue {
private:
    std::queue<T> queue;
    std::mutex mtx;

public:
    void push(T value) {
        std::lock_guard<std::mutex> lock(mtx);
        queue.push(value);
    }
    bool pop(T& value) {
        std::lock_guard<std::mutex> lock(mtx);
        if (queue.empty()) return false;
        value = queue.front();
        queue.pop();
        return true;
    }
    bool empty() {
        std::lock_guard<std::mutex> lock(mtx);
        return queue.empty();
    }
    size_t size() {
        std::lock_guard<std::mutex> lock(mtx);
        return queue.size();
    }
};

template <typename T>
class ThreadSafeStack {
private:
    std::stack<T> stack;
    std::mutex mtx;

public:
    void push(T value) {
        std::lock_guard<std::mutex> lock(mtx);
        stack.push(value);
    }
    bool pop(T& value) {
        std::lock_guard<std::mutex> lock(mtx);
        if (stack.empty()) return false;
        value = stack.top();
        stack.pop();
        return true;
    }
    bool empty() {
        std::lock_guard<std::mutex> lock(mtx);
        return stack.empty();
    }
    size_t size() {
        std::lock_guard<std::mutex> lock(mtx);
        return stack.size();
    }
};

// -------- Problem 1: Producer–Consumer --------
void producerConsumerProblem() {
    ThreadSafeQueue<std::string> messageQueue;
    const int NUM_PRODUCERS = 3;
    const int NUM_CONSUMERS = 2;
    const int MESSAGES_PER_PRODUCER = 5;

    std::atomic<int> messages_produced(0);
    std::vector<std::thread> producers, consumers;

    auto producer = [&](int id) {
        for (int i = 0; i < MESSAGES_PER_PRODUCER; ++i) {
            std::string message = "Producer " + std::to_string(id) + " Message " + std::to_string(i);
            messageQueue.push(message);
            messages_produced++;
            std::cout << "[Produced] p" << id << ": " << message << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    };

    auto consumer = [&]() {
        int consumed = 0;
        while (consumed < NUM_PRODUCERS * MESSAGES_PER_PRODUCER) {
            std::string msg;
            if (messageQueue.pop(msg)) {
                consumed++;
                std::cout << "    [Consumed] " << msg << std::endl;
            } else {
                if (messages_produced == NUM_PRODUCERS * MESSAGES_PER_PRODUCER) break;
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
            }
        }
    };

    for (int i = 0; i < NUM_PRODUCERS; ++i) producers.emplace_back(producer, i);
    for (int i = 0; i < NUM_CONSUMERS; ++i) consumers.emplace_back(consumer);

    for (auto& t : producers) t.join();
    for (auto& t : consumers) t.join();
}

// -------- Problem 2: Undo–Redo --------
void undoRedoProblem() {
    ThreadSafeStack<std::string> undoStack;
    ThreadSafeStack<std::string> redoStack;
    std::string currentText = "";

    auto editText = [&](const std::string& newText) {
        undoStack.push(currentText);
        while (!redoStack.empty()) {
            std::string tmp;
            redoStack.pop(tmp); // clear redo after new edit
        }
        currentText = newText;
        std::cout << "[Edit ] Current text: " << currentText << std::endl;
    };

    auto undo = [&]() {
        std::string prev;
        if (undoStack.pop(prev)) {
            redoStack.push(currentText);
            currentText = prev;
            std::cout << "[Undo ] Current text: " << currentText << std::endl;
        }
    };

    auto redo = [&]() {
        std::string next;
        if (redoStack.pop(next)) {
            undoStack.push(currentText);
            currentText = next;
            std::cout << "[Redo ] Current text: " << currentText << std::endl;
        }
    };

    editText("Hello");
    editText("Hello World");
    editText("Hello Universe");
    undo();
    undo();
    redo();
    editText("Hello Galaxy");
}

int main() {
    std::cout << "== Problem 1: Producer–Consumer ==\n";
    producerConsumerProblem();

    std::cout << "\n== Problem 2: Undo–Redo ==\n";
    undoRedoProblem();
    return 0;
}


