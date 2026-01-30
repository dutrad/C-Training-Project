#pragma once

#include <queue>
#include <mutex>
#include <thread>
#include <atomic>
#include <memory> 
#include "SafeQueue.h"

template <typename T>
class WorkerThread
{
public:
    WorkerThread() : m_queue(std::make_unique<SafeQueue<T>>()) {};
    ~WorkerThread() = default;

    bool isFinished() { return m_isFinished.load(); };

    void start()
    {
        m_thread = std::make_unique<std::thread>(&WorkerThread::mainLoop, this);
    }
    void stop()
    {
        m_exitFlag.store(true);
        if (m_thread && m_thread->joinable())
        {
            m_thread->join();
        }
        m_isFinished.store(true);
    }

    bool push(const T& item)
    {
        if (m_exitFlag.load()) return false;
        if (m_queue)
        {
            m_queue->push(item);
            return true;
        }
        return false;
    }

    void setStopFlag()
    {
        m_exitFlag.store(true);
    }

protected:
    virtual void execute(T& item) = 0;

private:
    std::unique_ptr<SafeQueue<T>> m_queue;
    std::atomic_bool m_exitFlag{false};
    std::atomic_bool m_isFinished{false};
    std::unique_ptr<std::thread> m_thread;

    void mainLoop()
    {
        while (!m_exitFlag.load() || !m_queue->empty())
        {
            if (!m_queue->empty())
            {
                T item;
                m_queue->pop(item);
                execute(item);
            }
            else
            {
                std::this_thread::yield();
            }
        }
        m_isFinished.store(true);
    }
};
