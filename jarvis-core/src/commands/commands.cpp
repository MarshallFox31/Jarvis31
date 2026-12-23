#include "commands.h"
#include "../workdir.h"
#include "../logger.h"

#include "search/linear.h"

#include "execute/executable.h"

#include <string>
#include <string_view>
#include <vector>
#include <filesystem>
#include <format>
#include <toml++/toml.hpp>
#include <print>


namespace fs = std::filesystem;

void CommandsService::set_cmd_dir(std::string path) {
	this->cmd_dir = fs::path(getRootDir() / path);
	logger::info("CommandsService", std::format("Set commands directory to {} ({})", path, this->cmd_dir));
}



//------------------------------------------------Init Functions------------------------------------------------

struct cmd_pair {
	std::vector<command> commands;
	std::vector<phrase> act_phrases;
};


cmd_pair load_cmd_toml(fs::path rt_dir, uint32_t index) {
	fs::path dir = rt_dir / "commands.toml";   //path to toml file
	toml::table tbl = toml::parse_file(dir.string());
	std::vector<command> local_cmd_list;
	std::vector<phrase> local_phrases_list;
	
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


				if (const toml::array* arr = (*t)["phrases"].as_array()) { //Load activation phrases
					for (auto& phrase : *arr) {
						local_phrases_list.push_back({phrase.value_or<std::string>(""), index});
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
			index++;
		}
	}

	return {local_cmd_list, local_phrases_list};
}


int16_t CommandsService::load_commands() {
	if (!this->commands_list.empty()) {
		this->commands_list.clear();
	}
	std::vector<command> temp_cmd_list;
	std::vector<phrase> temp_phrases_list;

	if (!fs::exists(this->cmd_dir) || !fs::is_directory(this->cmd_dir)) {
		logger::error("CommandsService", "Loading commands abort: Directory doesn't exsists.");
		return 1250;
	}

	for (const auto& subdir : fs::directory_iterator(this->cmd_dir)) {
		auto tmp = load_cmd_toml(subdir.path(), static_cast<uint32_t>(temp_cmd_list.size()));
		for (auto& elem : tmp.commands) {
			if (!elem.name.empty() && !(elem.path.empty() && elem.type != "say")) {
				temp_cmd_list.push_back(std::move(elem));
			}
		}
		for (auto& elem : tmp.act_phrases) {
			temp_phrases_list.push_back(std::move(elem));
		}
	}
	
	this->commands_list = std::move(temp_cmd_list);
	this->phrases_list = std::move(temp_phrases_list);
	
	logger::info("CommandsService", std::format("Loaded {} commands.", this->commands_list.size()));

	return 0;
}


//---------------------------------------------------Runtime----------------------------------------------------


std::expected<uint32_t, failed> CommandsService::find(std::string text) {
	auto res = linear_find(this->phrases_list, text);
	return res;
}


void CommandsService::print_cmd_name(uint32_t index) {
	std::println(stdout, "Command name: {}", this->commands_list[index].name);
}

void CommandsService::execute(uint32_t index) {
	auto args = this->commands_list[index].path;
	run_type_exec(std::vector<std::string> {args}, true);
}
