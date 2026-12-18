#pragma once

#include <deque>
#include <mutex>
#include <condition_variable>
#include <string>

struct CommandInput {
	std::string source; //Where command comes from
	std::string text; //Raw text of command
};

class CommandQueue {
public:
	void push(CommandInput command); //Add command to queue
	CommandInput wait(); //Wait for command
	//bool is_empty();
private:
	std::deque<CommandInput> queue;
	std::mutex mtx;
	std::condition_variable cv;
};
