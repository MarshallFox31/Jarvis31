#pragma once
#include <string>


struct command {
	std::string name;
	std::string type; //Type of action: lua, executable, say
	std::string path; //Path to file (if type = lua or exec)

	std::vector<std::string> reply_list; //Audio reply (file names in replics folder)
};

struct phrase {
	std::string text;  //Activation phrase
	uint32_t cmd_index;
};


