#include "ThreadPool.hpp"
ThreadPool::ThreadPool(size_t Num) : stop(false),resTask(0)
{
    for (size_t i = 0; i < Num; i++)
        workers.emplace_back([this]
                             { WorkSpace(); });
}
ThreadPool::~ThreadPool()
{
    {
        std::unique_lock<std::mutex> lock(queueMutex);
        stop = true;
    }
    cv.notify_all();
    for (auto &it : workers)
        it.join();
}
void ThreadPool::WorkSpace()
{
    while (true)
    {
        std::function<void()> task;
        {
            std::unique_lock<std::mutex> lock(queueMutex);
            cv.wait(lock, [this]
                    { return stop || !que.empty(); });
            if (stop && que.empty())
                return;
            task = std::move(que.front());
            que.pop();
        }
        task();
        resTask--;
        cv_waitall.notify_one();
    }
}
void ThreadPool::waitAll()
{
    std::unique_lock<std::mutex> lock(queueMutex);
    cv_waitall.wait(lock,[this]{return resTask==0;});
}
