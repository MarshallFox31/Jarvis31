add_executable(Jarvis-core
	src/commands/CommandQueue.cpp
	src/commands/commands.cpp
	src/commands/search/linear.cpp
	src/jarvis.cpp
	src/logger.cpp
	src/config.cpp
)

target_compile_options(Jarvis-core PRIVATE
	-Wall -Wextra -Wpedantic -Wconversion)
