#pragma once

#include <queue>
#include <mutex>

template <class T>
class SafeQueue
{
private:
    std::queue<T> _queue;
    std::mutex _mutex;
public:
    void push(T item) {
        std::lock_guard<std::mutex> lock(_mutex);
        _queue.push(item);
    }

    T pop_front() {
        std::lock_guard<std::mutex> lock(_mutex);
        T item = _queue.front();
        _queue.pop();
        return item;
    }

    bool empty(){
        std::lock_guard<std::mutex> lock(_mutex);
        return _queue.empty();
    }
};
