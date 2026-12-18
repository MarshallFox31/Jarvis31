#pragma once

#include <filesystem>


#ifdef __linux__
	inline const std::filesystem::path& getRootDir() {
		static const std::filesystem::path root = std::filesystem::read_symlink("/proc/self/exe").parent_path();
		return root;
	}
#endif
