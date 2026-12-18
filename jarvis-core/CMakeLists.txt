add_executable(Jarvis-core
	src/jarvis.cpp
	src/commands/CommandQueue.cpp
	src/commands/commands.cpp
	src/logger.cpp
)

target_compile_options(Jarvis-core PRIVATE
	-Wall -Wextra -Wpedantic -Wconversion)
