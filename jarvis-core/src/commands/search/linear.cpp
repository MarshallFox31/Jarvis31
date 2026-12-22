#include "linear.h"
#include "../cmd_types.h"

#include <string_view>

std::expected<uint32_t, failed> linear_find(std::vector<phrase>& phrase_vec, std::string_view text) {
	for (phrase& elem : phrase_vec) {
		if (elem.text == text) {
			return elem.cmd_index;
		}
	}
	return std::unexpected(failed{});
}
