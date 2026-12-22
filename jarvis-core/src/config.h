#pragma once

#include <string>


namespace config {
	extern std::string workdir;
	extern std::string cmd_dir;
	extern std::string reply_dir;

	bool load_config();
}
