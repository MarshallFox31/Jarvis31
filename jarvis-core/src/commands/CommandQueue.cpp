#include "CommandQueue.h"

void CommandQueue::push(CommandInput command) {
	{
		std::lock_guard<std::mutex> lock(mtx);
		queue.push_back(std::move(command));
	}
	cv.notify_one();
}

/*bool CommandQueue::is_empty() {
	std::lock_guard<std::mutex> lock(mtx);
	return queue.empty();
}*/

CommandInput CommandQueue::wait() {
	std::unique_lock<std::mutex> lock(mtx);
	cv.wait(lock, [this] { return !this->queue.empty(); });

	CommandInput cmd = std::move(queue.front());
	queue.pop_front();
	return cmd;
}
