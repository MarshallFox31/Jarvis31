#include "workdir.h"
#include "commands/CommandQueue.h"
#include "commands/commands.h"
#include "logger.h"
#include "config.h"

#include <print>
#include <format>



void executive_loop(CommandsService commands) {
	std::print("Executive loop\n");
	CommandQueue queue;

	queue.push({"test1", "test"});
	queue.push({"test2", "спасибо"});
	queue.push({"test", "test"});

	while(true) {
		CommandInput command = queue.wait();
		//std::print("[EQUE]: Received command \"{}\"\n", command.text);
		logger::info("exec_loop", std::format("Received command \"{}\" from {}", command.text, command.source));
		
		auto res = commands.find(command.text);
		if (res) {
			commands.print_cmd_name(res.value());
		} else {
			std::println(stdout, "No.");
		}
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

	if (!config::load_config()) {
		logger::shutdown();
		return -1;
	}

	cmdService.set_cmd_dir(config::cmd_dir);

	if(auto res = cmdService.load_commands()) {
		logger::shutdown();
		return res;
	}
	
	

	executive_loop(cmdService);

}	
