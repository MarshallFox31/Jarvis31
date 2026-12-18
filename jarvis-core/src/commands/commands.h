#pragma once

#include <string>
#include <vector>
#include <expected>
#include <cstdint>

struct command {
	std::string name;
	std::string type; //Type of action: lua, executable, say
	std::string path; //Path to file (if type = lua or exec)

	std::vector<std::string> reply_list; //Audio reply (file names in replics folder)
};


class CommandsService {
public:
	void set_cmd_dir(std::string path);
	std::expected<void, uint16_t> load_commands();
	void execute(std::string_view cmd_txt);
private:
	std::string cmd_dir;
	std::vector<command> commands_list;
};
