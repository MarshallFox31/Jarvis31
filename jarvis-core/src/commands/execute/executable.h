#pragma once

#include "../cmd_types.h"
#include "../../logger.h"
#include "../../config.h"

#include <spawn.h>
#include <fcntl.h>
#include <unistd.h>
#include <string>
#include <vector>
#include <format>

#ifdef __linux__

bool run_type_exec(std::vector<std::string> args, const bool open_terminal = false) {
	extern char** env;

	if (args.empty()) {
		logger::error("cmd_run", "shell command is empty");
		return false;
	}

	if (open_terminal) {
		if (config::terminal.empty()) {
			logger::error("cmd_run", "Can't open terminal: there is no \"terminal\" field in config");
		}
		args.insert(args.begin(), config::terminal.begin(), config::terminal.end());
	}
	
	std::vector<char*> argv;
	for (auto& arg : args) {
		argv.push_back(arg.data());
	}
	argv.push_back(nullptr);

	posix_spawn_file_actions_t actions;
	posix_spawn_file_actions_init(&actions);

	posix_spawn_file_actions_addopen(&actions, STDIN_FILENO, "/dev/null", O_RDONLY, 0);
	posix_spawn_file_actions_addopen(&actions, STDOUT_FILENO, "/dev/null", O_WRONLY, 0);
	posix_spawn_file_actions_addopen(&actions, STDERR_FILENO, "/dev/null", O_WRONLY, 0);

	posix_spawnattr_t attr;
	posix_spawnattr_init(&attr);
	posix_spawnattr_setflags(&attr, POSIX_SPAWN_SETSID);

	pid_t pid;
	if (auto e = posix_spawnp(&pid, argv[0], nullptr, nullptr, argv.data(), environ); e != 0) {
		logger::error("cmd_run", std::format("error during crating process. Error code: {}", e));
		return false;
	}

	posix_spawnattr_destroy(&attr);
	posix_spawn_file_actions_destroy(&actions);

	return true;
}

#endif
