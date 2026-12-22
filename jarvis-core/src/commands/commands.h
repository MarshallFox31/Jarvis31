#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include <expected>

#include "search/failed.h"
#include "cmd_types.h"


class CommandsService {
public:
	void set_cmd_dir(std::string path);
	int16_t load_commands();
	std::expected<uint32_t, failed> find(std::string text);
	void execute(std::string_view cmd_txt);

	void print_cmd_name(uint32_t index); //TEMPORARY
private:
	std::string cmd_dir;
	std::vector<phrase> phrases_list;
	std::vector<command> commands_list;
};
