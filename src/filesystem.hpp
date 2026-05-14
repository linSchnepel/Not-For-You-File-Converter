#pragma once

#include <filesystem>
#include <vector>

namespace fs_util {
    std::filesystem::path defaultDirectory();

    // TODO: more than just png
    std::vector<std::filesystem::path> scanForPng(
        const std::filesystem::path& root,
        int maxDepth = 3
    );

}