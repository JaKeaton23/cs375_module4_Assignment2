#include <stack>
#include <mutex>
#include <thread>
#include <vector>
#include <iostream>
#include <chrono>

template <typename T>
class ThreadSafeStack {
private:
    std::stack<T> st;
    std::mutex mtx;

public:
    void push(const T& value) {
        std::lock_guard<std::mutex> lock(mtx);
        st.push(value);
    }

    bool pop(T& out) {
        std::lock_guard<std::mutex> lock(mtx);
        if (st.empty()) return false;
        out = st.top();
        st.pop();
        return true;
    }

    bool empty() {
        std::lock_guard<std::mutex> lock(mtx);
        return st.empty();
    }

    size_t size() {
        std::lock_guard<std::mutex> lock(mtx);
        return st.size();
    }
};

void demo() {
    ThreadSafeStack<int> s;
    std::vector<std::thread> threads;

    auto pusher = [&](int id){
        for (int i = 0; i < 5; ++i) {
            int v = id * 100 + i;
            s.push(v);
            std::cout << "[push T" << id << "] " << v << "\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(60));
        }
    };

    auto popper = [&](){
        for (int i = 0; i < 12; ++i) {
            int v;
            if (s.pop(v)) std::cout << "    [pop] " << v << "\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(90));
        }
    };

    threads.emplace_back(pusher, 1);
    threads.emplace_back(pusher, 2);
    threads.emplace_back(pusher, 3);
    threads.emplace_back(popper);

    for (auto& t : threads) t.join();
}

int main() {
    demo();
    return 0;
}
