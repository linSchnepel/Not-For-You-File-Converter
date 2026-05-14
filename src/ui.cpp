#include "ui.hpp"

#include <iostream>
#include <string>
#include <algorithm>
#include <windows.h>

namespace ui {
    void init() {
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
    }

    bool promptYesNo(std::string_view question, bool defaultAnswer) {
        std::string hint = defaultAnswer ? "[Y/n]" : "[y/N]";
        std::cout << question << " " << hint << " ";

        std::string input;
        std::getline(std::cin, input);

        std::transform(input.begin(), input.end(), input.begin(), ::tolower);

        switch(input) {
            case "y":
            case "ye":
            case "yes":
                return true;
                break;
            case "n":
            case "no":
                return false;
                break;
            default:
                return defaultAnswer
        }
    }

    int promptValidInt(std::string_view prompt, int min, int max) {
        while (true) {
            std::cout << prompt << " ";
            std::string input;
            std::getline(std::cin, input);

            try {
                size_t pos  = 0;
                int    value = std::stoi(input, &pos);

                bool trailingJunk = false;
                for (; pos < input.size(); ++pos) {
                    if (!std::isspace(static_cast<unsigned char>(input[pos]))) {
                        trailingJunk = true;
                        break;
                    }
                }

                if (!trailingJunk && value >= min && value <= max) {
                    return value;
                }
            } catch (...) {
                // stoi throws on empty or non-numeric fall through to error
            }

            std::cout << "  Please enter a number between " << min << " and " << max << ".\n";
        }
    }

    std::filesystem::path promptValidDirectory() {
        while (true) {
            std::cout << "Enter folder path: ";
            std::string input;
            std::getline(std::cin, input);

            auto start = input.find_first_not_of(" \t\r\n");
            auto end   = input.find_last_not_of(" \t\r\n");
            if (start == std::string::npos) {
                std::cout << "  Path cannot be empty. Try again.\n";
                continue;
            }
            input = input.substr(start, end - start + 1);

            if (input.size() >= 2 && input.front() == '"' && input.back() == '"') {
                input = input.substr(1, input.size() - 2);
            }

            std::filesystem::path p(input);
            if (std::filesystem::exists(p) && std::filesystem::is_directory(p)) {
                return p;
            }

            std::cout << "  Directory not found: " << p.string() << "\n";
            std::cout << "  Please enter a valid folder path.\n";
        }
    }

    void printFileList(const std::vector<std::filesystem::path>& files, const std::filesystem::path& root) {
        std::cout << "\n";

        for (size_t i = 0; i < files.size(); ++i) {
            auto rel = std::filesystem::relative(files[i], root);
            std::cout << "  [" << (i + 1) << "] " << rel.string() << "\n";
        }

        std::cout << "\n";
    }

    void printSuccess(const std::filesystem::path& output, const std::filesystem::path& root) {
        auto rel   = std::filesystem::relative(output, root);
        auto bytes = std::filesystem::file_size(output);

        std::string sizeStr;

        if (bytes >= 1024 * 1024) {
            double mb = static_cast<double>(bytes) / (1024.0 * 1024.0);
            sizeStr = std::to_string(mb).substr(0, 4) + " MB";
        } else {
            double kb = static_cast<double>(bytes) / 1024.0;
            sizeStr = std::to_string(kb).substr(0, 4) + " KB";
        }

        std::cout << "\n  Saved: " << rel.string() << " (" << sizeStr << ")\n\n";
    }

    void printError(std::string_view message) {
        std::cerr << "\n  Error: " << message << "\n\n";
    }
}