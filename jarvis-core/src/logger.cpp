#include "logger.h"

#include <string>
#include <print>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <chrono>
#include <utility>



namespace logger {
namespace {
	enum class level {
		info,
		error
	};

	struct log_entry {
		level lvl;
		std::string source;
		std::string text;
	};

	std::queue<log_entry> queue;
	std::condition_variable cv;
	std::mutex mtx;

	bool stop = false;    //Stop thread
	std::thread thread;


	
	void logger_worker() {
		std::unique_lock lock(mtx);
		while(true) {
			cv.wait(lock, [] { return stop || !queue.empty(); });   //Wait for stop signal or new logs

			auto time = std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());  //Current time

			if(queue.empty()) {    //Stopping thread
				lock.unlock();
				std::println(stdout, "[{:%m-%d %H:%M:%S}] [Logger/INFO]: Shutting down logger thread", time);
				return;
			}
			
			auto log = std::move(queue.front());
			queue.pop();

			lock.unlock();
			
			switch(log.lvl) {   //Print logs
				case level::info:
					std::println(stdout, "[{:%m-%d %H:%M:%S}] [{}/INFO]: {}", time, log.source, log.text);
					break;
				case level::error:
					std::println(stderr, "[{:%m-%d %H:%M:%S}] [{}/ERROR]: {}", time, log.source, log.text);
					break;
			}

			lock.lock();
			
		}
	}

	void push(log_entry entry) {  //Push log into queue
		{
			std::lock_guard<std::mutex> lock(mtx);
			queue.push(std::move (entry));
		}
		cv.notify_one();
	}

}



void init() {
	thread = std::thread(logger_worker);
}

void shutdown() {
	{
		std::lock_guard lock(mtx);
		stop = true;
	}
	cv.notify_one();
	thread.join();
}

void info(std::string source, std::string text) { push({level::info, std::move(source), std::move(text)}); }
void error(std::string source, std::string text) { push({level::error, std::move(source), std::move(text)}); }
}
