#include <vector>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <queue>
#include <functional>
#include <utility>
#include <atomic>

class ThreadPool
{
public:
    ThreadPool(size_t Num);
    ~ThreadPool();
    template <typename F>
    void push(F &&task)
    {
        resTask++;
        {
            std::unique_lock<std::mutex> lock(queueMutex);
            que.emplace(std::forward<F>(task));
        }
        cv.notify_one();
    }
    void waitAll();

private:
    std::mutex queueMutex;
    std::condition_variable cv,cv_waitall;
    bool stop;
    std::queue<std::function<void()>> que;
    std::vector<std::thread> workers;
    std::atomic<int>resTask;
    void WorkSpace();
};