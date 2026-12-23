#pragma once

#include <string>
#include <vector>


namespace config {
	extern std::string cmd_dir;
	extern std::string reply_dir;

	extern std::vector<std::string> terminal;

	bool load_config();
}
