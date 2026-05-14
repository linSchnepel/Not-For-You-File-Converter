#pragma once

#include <expected>
#include <filesystem>
#include <string>
#include <vector>

// ---------------------------------------------------------------------------
// Error types
// ---------------------------------------------------------------------------

enum class ConvertError {
    LoadFailed,
    EncodeFailed,
    WriteFailed
};

struct ConvertFailure {
    ConvertError code;
    std::string  message;
};

// ---------------------------------------------------------------------------
// Result alias
// ---------------------------------------------------------------------------

template<typename T>
using Result = std::expected<T, ConvertFailure>;

struct AppState {
    std::filesystem::path              scan_directory;
    std::vector<std::filesystem::path> found_files;    // filtered .png only. TODO
    std::filesystem::path              selected_file;
};