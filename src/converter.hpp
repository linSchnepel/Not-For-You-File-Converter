#pragma once

#include "types.hpp"
#include <filesystem>

namespace converter {
    // For now, PNG to lossless WebP. TODO
    Result<std::filesystem::path> toWebP(const std::filesystem::path& source);
}