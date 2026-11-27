#pragma once

#include <queue>
#include <mutex>
#include <thread>
#include <functional>
#include "SafeQueue.hpp"

template <class T>
class WorkerThread
{
private:
    std::thread _worker;
    std::function<void(T&)> _work;
    std::atomic_bool _exit{false};
    SafeQueue<T> _inputQueue;

    void WLoop() {
        while (!_exit || !_inputQueue.empty()) {
            if (!_inputQueue.empty()) {
                T item = _inputQueue.pop_front();
                _work(item);
            }
            else {
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
                continue;
            }
        }
    }
public:
    WorkerThread(std::function<void(T&)> work) {
        _work = work;
    };
    ~WorkerThread() = default;

    bool start() {
        if (_worker.joinable()) return false;
        _worker = std::thread(&WorkerThread::WLoop, this);
        return true;
    }

    void push(const T& item) {
        _inputQueue.push(item);
    }

    void stop() {
        _exit = true;
    }

    bool done() const {
        if (_worker.joinable()) return false;
    }

    void join() {
        stop();
        if (_worker.joinable()) _worker.join();
    }
};
