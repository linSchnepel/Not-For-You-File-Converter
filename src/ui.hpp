#pragma once

#include <filesystem>
#include <string_view>
#include <vector>

namespace ui {
    void init();

    bool promptYesNo(std::string_view question, bool defaultAnswer = false);

    int promptValidInt(std::string_view prompt, int min, int max);

    std::filesystem::path promptValidDirectory();

    void printFileList(
        const std::vector<std::filesystem::path>& files,
        const std::filesystem::path& root
    );

    void printSuccess(
        const std::filesystem::path& output,
        const std::filesystem::path& root
    );

    void printError(std::string_view message);
}