#include <queue>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <vector>
#include <iostream>
#include <chrono>

template <typename T>
class ThreadSafeQueue {
private:
    std::queue<T> q;
    std::mutex mtx;
    std::condition_variable cv;

public:
    void push(const T& value) {
        {
            std::lock_guard<std::mutex> lock(mtx);
            q.push(value);
        }
        cv.notify_one();
    }

    // Blocking pop: waits until an item is available
    T wait_and_pop() {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [&]{ return !q.empty(); });
        T value = q.front();
        q.pop();
        return value;
    }

    // Non-blocking pop
    bool try_pop(T& out) {
        std::lock_guard<std::mutex> lock(mtx);
        if (q.empty()) return false;
        out = q.front();
        q.pop();
        return true;
    }

    bool empty() {
        std::lock_guard<std::mutex> lock(mtx);
        return q.empty();
    }

    size_t size() {
        std::lock_guard<std::mutex> lock(mtx);
        return q.size();
    }
};

void demo() {
    ThreadSafeQueue<int> q;
    std::vector<std::thread> threads;

    // 2 producers
    for (int p = 0; p < 2; ++p) {
        threads.emplace_back([&, p] {
            for (int i = 0; i < 10; ++i) {
                int v = p * 100 + i;
                q.push(v);
                std::cout << "[P" << p << "] -> " << v << "\n";
                std::this_thread::sleep_for(std::chrono::milliseconds(40));
            }
        });
    }

    // 1 consumer
    threads.emplace_back([&] {
        for (int i = 0; i < 20; ++i) {
            int v = q.wait_and_pop();
            std::cout << "    [C] <- " << v << "\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(70));
        }
    });

    for (auto& t : threads) t.join();
}

int main() {
    demo();
    return 0;
}
