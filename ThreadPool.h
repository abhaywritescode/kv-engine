#pragma once

#include <vector>
#include <queue>
#include <functional>
#include <thread>
#include <condition_variable>
#include <mutex>

class ThreadPool {
private:
	std::queue<std::function<void()>> taskQueue;
	std::vector<std::thread> threads;

	std::mutex mtx;
	std::condition_variable cv;
	bool stop;

public:
	ThreadPool(size_t n) : stop(false) {
		threads.reserve(n);

		for (size_t i = 0; i < n; i++) {
			threads.emplace_back([this] {
				while (true) {
					std::unique_lock<std::mutex> lock(mtx);
					cv.wait(lock, [this] {
						return stop || !taskQueue.empty();
					});
					if (stop && taskQueue.empty()) return;
					auto task = std::move(taskQueue.front());
					taskQueue.pop();
					lock.unlock();

					task();
				}
			});
		}
	}

	void execute(std::function<void()> task) {
		std::unique_lock<std::mutex> lock(mtx);
		taskQueue.push(std::move(task));
		lock.unlock();
		cv.notify_all();
	}

	~ThreadPool() {
		std::unique_lock<std::mutex> lock(mtx);
		stop = true;
		lock.unlock();
		cv.notify_all();
		
		for (auto& t : threads) {
			t.join();
		}
	}
};