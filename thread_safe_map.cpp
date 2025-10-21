#include <unordered_map>
#include <mutex>
#include <thread>
#include <vector>
#include <iostream>
#include <chrono>
#include <string>

template <typename K, typename V>
class ThreadSafeMap {
private:
    std::unordered_map<K, V> m;
    std::mutex mtx;

public:
    void insert_or_assign(const K& key, const V& value) {
        std::lock_guard<std::mutex> lock(mtx);
        m[key] = value;
    }

    bool get(const K& key, V& out) {
        std::lock_guard<std::mutex> lock(mtx);
        auto it = m.find(key);
        if (it == m.end()) return false;
        out = it->second;
        return true;
    }

    bool erase(const K& key) {
        std::lock_guard<std::mutex> lock(mtx);
        return m.erase(key) > 0;
    }

    size_t size() {
        std::lock_guard<std::mutex> lock(mtx);
        return m.size();
    }
};

void demo() {
    ThreadSafeMap<std::string, int> tsmap;
    std::vector<std::thread> threads;

    auto writer = [&](int id){
        for (int i = 0; i < 5; ++i) {
            std::string key = "k" + std::to_string(id) + "_" + std::to_string(i);
            int value = id * 10 + i;
            tsmap.insert_or_assign(key, value);
            std::cout << "[W" << id << "] set " << key << " = " << value << "\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
    };

    auto reader = [&](){
        for (int i = 0; i < 12; ++i) {
            std::string key = "k1_" + std::to_string(i % 5);
            int out;
            if (tsmap.get(key, out)) {
                std::cout << "    [R] " << key << " -> " << out << "\n";
            } else {
                std::cout << "    [R] " << key << " missing\n";
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(80));
        }
    };

    threads.emplace_back(writer, 1);
    threads.emplace_back(writer, 2);
    threads.emplace_back(reader);

    for (auto& t : threads) t.join();
    std::cout << "Final size: " << tsmap.size() << "\n";
}

int main() {
    demo();
    return 0;
}
