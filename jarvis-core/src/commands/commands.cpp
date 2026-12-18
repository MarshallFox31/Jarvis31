#include "commands.h"
#include "../workdir.h"
#include "../logger.h"

#include <string>
#include <vector>
#include <filesystem>
#include <format>
#include <expected>
#include <toml++/toml.hpp>

namespace fs = std::filesystem;

void CommandsService::set_cmd_dir(std::string path) {
	this->cmd_dir = fs::path(getRootDir() / path);
	logger::info("CommandsService", std::format("Set commands directory to {} ({})", path, this->cmd_dir));
}



//------------------------------------------------Init Functions------------------------------------------------


std::vector<command> load_cmd_toml(fs::path rt_dir) {
	fs::path dir = rt_dir / "commands.toml";   //path to toml file
	toml::table tbl = toml::parse_file(dir.string());
	std::vector<command> local_cmd_list;
	
	if (auto arr = tbl["command"].as_array()) {
		local_cmd_list.reserve(arr->size());
		
		for (const auto& cmd : *arr) {
			if (auto t = cmd.as_table()) {
				command command;
				command.type = (*t)["type"].value_or<std::string>(""); //Load type
				command.name = (*t)["name"].value_or<std::string>(""); //Load name
				
				if (const toml::array* arr = (*t)["reply"].as_array()) { //Load replies
					for (auto& rep : *arr) {
						command.reply_list.push_back(rep.value_or<std::string>(""));
					}
				}

				std::string_view file = (*t)["file"].value_or<std::string_view>(""); //Load file
				if (!file.empty()) {
					command.path = file.data();
				} else {
					command.path = "";
				}

				local_cmd_list.push_back(std::move(command));
			}
		}
	}

	return local_cmd_list;
}


std::expected<void, uint16_t> CommandsService::load_commands() {
	if (!this->commands_list.empty()) {
		this->commands_list.clear();
	}
	std::vector<command> temp_cmd_list;

	if (!fs::exists(this->cmd_dir) || !fs::is_directory(this->cmd_dir)) {
		logger::error("CommandsService", "Loading commands abort: Directory doesn't exsists.");
		return std::unexpected(1250);
	}

	for (const auto& subdir : fs::directory_iterator(this->cmd_dir)) {
		for (auto& elem : load_cmd_toml(subdir.path())) {
			if (!elem.name.empty() && !elem.path.empty() && elem.type != "say") {
				temp_cmd_list.push_back(std::move(elem));
			}
		}
	}
	
	this->commands_list = std::move(temp_cmd_list);
	
	logger::info("CommandsService", std::format("Loaded {} commands.", this->commands_list.size()));

	return {};
}
