#include "workdir.h"
#include "commands/CommandQueue.h"
#include "commands/commands.h"
#include "logger.h"

#include <print>
#include <format>



void executive_loop() {
	std::print("Executive loop\n");
	CommandQueue queue;

	queue.push({"test1", "test"});
	queue.push({"test2", "yeah"});

	while(true) {
		CommandInput command = queue.wait();
		//std::print("[EQUE]: Received command \"{}\"\n", command.text);
		logger::info("exec_loop", std::format("Received command \"{}\" from {}", command.text, command.source));
	}
}



int main() {
	std::print("Jarvis31 v0.1\nMade by Marshall31\n");
	std::print("-----------------------------------------------------------\n");

	//INIT
	logger::init();	
	logger::info("Init", "Begin initialization");
	
	logger::info("Init", std::format("Jarvis root directory absolute path: {}", getRootDir().string()));

	CommandsService cmdService;

	cmdService.set_cmd_dir("resources/commands1");

	if(auto res = cmdService.load_commands(); !res) {
		logger::shutdown();
		return res.error();
	}
	
	

	executive_loop();

}	
