#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>

template <typename T>
class SafeQueue {
public:
    void push(const T& item) {
        std::lock_guard<std::mutex> lock(_mutex);
        _queue.push(item);
        _condVar.notify_one();
    }

    void pop(T& item) {
        std::unique_lock<std::mutex> lock(_mutex);
        _condVar.wait(lock, [this]() { return !_queue.empty(); });
        item = _queue.front();
        _queue.pop();
    }

    bool empty() {
        std::lock_guard<std::mutex> lock(_mutex);
        return _queue.empty();
    }

private:
    std::queue<T> _queue;
    std::mutex _mutex;
    std::condition_variable _condVar;
};
