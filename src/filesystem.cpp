#include "filesystem.hpp"

#include <algorithm>
#include <string>
#include <windows.h>
#include <shlobj.h>

namespace fs_util {
    namespace {
        // If the entry directory is root, then skip these
        constexpr std::string_view SKIP_DIRS[] = {
            "$RECYCLE.BIN",
            "System Volume Information",
            "$WinREAgent"
        };

        bool shouldSkip(const std::filesystem::path& p) {
            std::string name = p.filename().string();
            for (auto& s : SKIP_DIRS) {
                if (name == s) return true;
            }
            return false;
        }

        std::string toLower(std::string s) {
            std::transform(s.begin(), s.end(), s.begin(), ::tolower);
            return s;
        }
    }

    std::filesystem::path defaultDirectory() {
        PWSTR rawPath = nullptr;
        HRESULT hr = SHGetKnownFolderPath(FOLDERID_Downloads, 0, nullptr, &rawPath);

        std::filesystem::path dir;

        if (SUCCEEDED(hr)) {
            // TODO: change
            dir = std::filesystem::path(rawPath) / "files_conversion";
        } else {
            dir = std::filesystem::current_path() / "files_conversion";
        }

        CoTaskMemFree(rawPath);

        std::filesystem::create_directories(dir);
        return dir;
    }

    std::vector<std::filesystem::path> scanForPng(const std::filesystem::path& root, int maxDepth) {
        std::vector<std::filesystem::path> results;

        if (!std::filesystem::exists(root) || !std::filesystem::is_directory(root)) {
            return results;
        }

        auto options = std::filesystem::directory_options::skip_permission_denied;

        for (auto it  = std::filesystem::recursive_directory_iterator(root, options);
                  it != std::filesystem::recursive_directory_iterator();
                ++it) {
            const auto& entry = *it;

            auto rel   = std::filesystem::relative(entry.path(), root);
            int  depth = static_cast<int>(std::distance(rel.begin(), rel.end())) - 1;

            if (depth > maxDepth) {
                if (entry.is_directory()) {
                    it.disable_recursion_pending();
                }
                continue;
            }

            if (entry.is_directory() && shouldSkip(entry.path())) {
                it.disable_recursion_pending();
                continue;
            }

            if (!entry.is_regular_file()) continue;

            // TODO: More than just PNG
            std::string ext = toLower(entry.path().extension().string());
            if (ext == ".png") {
                results.push_back(entry.path());
            }
        }

        return results;
    }
}