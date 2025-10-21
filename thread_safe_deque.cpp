#include <deque>
#include <mutex>
#include <thread>
#include <vector>
#include <iostream>
#include <chrono>

template <typename T>
class ThreadSafeDeque {
private:
    std::deque<T> deque_;
    std::mutex mtx;

public:
    void push_front(T value) {
        std::lock_guard<std::mutex> lock(mtx);
        deque_.push_front(value);
    }

    void push_back(T value) {
        std::lock_guard<std::mutex> lock(mtx);
        deque_.push_back(value);
    }

    bool pop_front(T& value) {
        std::lock_guard<std::mutex> lock(mtx);
        if (deque_.empty()) return false;
        value = deque_.front();
        deque_.pop_front();
        return true;
    }

    bool pop_back(T& value) {
        std::lock_guard<std::mutex> lock(mtx);
        if (deque_.empty()) return false;
        value = deque_.back();
        deque_.pop_back();
        return true;
    }

    bool empty() {
        std::lock_guard<std::mutex> lock(mtx);
        return deque_.empty();
    }

    size_t size() {
        std::lock_guard<std::mutex> lock(mtx);
        return deque_.size();
    }
};

void dequeTest() {
    ThreadSafeDeque<int> dq;
    std::vector<std::thread> threads;

    auto push_front = [&](int id){
        for (int i = 0; i < 5; ++i) {
            dq.push_front(id*100 + i);
            std::cout << "[T" << id << "] push_front: " << (id*100 + i) << "\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(80));
        }
    };

    auto push_back = [&](int id){
        for (int i = 0; i < 5; ++i) {
            dq.push_back(id*100 + i);
            std::cout << "[T" << id << "] push_back : " << (id*100 + i) << "\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(80));
        }
    };

    auto pop_front = [&](){
        for (int i = 0; i < 10; ++i) {
            int v;
            if (dq.pop_front(v)) std::cout << "    pop_front: " << v << "\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(120));
        }
    };

    auto pop_back = [&](){
        for (int i = 0; i < 10; ++i) {
            int v;
            if (dq.pop_back(v)) std::cout << "    pop_back : " << v << "\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(120));
        }
    };

    threads.emplace_back(push_front, 1);
    threads.emplace_back(push_back , 2);
    threads.emplace_back(pop_front);
    threads.emplace_back(pop_back);

    for (auto& t : threads) t.join();
}

int main() {
    dequeTest();
    return 0;
}

