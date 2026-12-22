#pragma once

#include "failed.h"

#include <vector>
#include <expected>
#include <string_view>
#include <cstdint>

struct phrase;

std::expected<uint32_t, failed> linear_find(std::vector<phrase>& phrase_vec, std::string_view text);
