#include "config.h"

#include <string>
#include <toml++/toml.hpp>
#include <filesystem>
#include <vector>
#include <ranges>

#include "workdir.h"
#include "logger.h"

namespace config {
	std::string cmd_dir;
	std::string reply_dir;

	std::vector<std::string> terminal;
}

std::vector<std::string> str_to_vec(std::string str) {
	std::vector<std::string> vec = std::ranges::to<std::vector<std::string>>(
		std::views::split(str, ' '));

	return vec;
}

bool config::load_config() {
	std::filesystem::path dir = getRootDir() / "resources/config.toml";
	toml::table tbl = toml::parse_file(dir.string());

	if (auto paths = tbl["paths"].as_table()) {
		cmd_dir   = (*paths)["commands_directory"].value_or<std::string>("");
		reply_dir = (*paths)["reply_directory"].value_or<std::string>("");
	} else {
		logger::error("load_config", "Can't find paths field in config file");
		return false;
	}

	if (auto jarvis = tbl["jarvis"].as_table()) {
		terminal = str_to_vec((*jarvis)["terminal"].value_or<std::string>(""));
	}

	return true;
}
