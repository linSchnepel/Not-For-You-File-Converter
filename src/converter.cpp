#include "converter.hpp"

// TODO
// #define STB_IMAGE_IMPLEMENTATION
// #include <stb_image.h>
// #include <webp/encode.h>

#include <ctime>
#include <fstream>

namespace converter {

// Builds new file, handles duplicates
    namespace {
        std::filesystem::path buildOutputPath(const std::filesystem::path& source) {
            auto output = source.parent_path() / (source.stem().string() + ".webp"); // TDODO: handle more than .webp

            if (!std::filesystem::exists(output)) {
                return output;
            }

            std::string stamped =
                source.stem().string() +
                "_" +
                std::to_string(std::time(nullptr)) +
                ".webp";

            return source.parent_path() / stamped;
        }
    }

    Result<std::filesystem::path> toWebP(const std::filesystem::path& source) {
        // TODO: Stub: real stb_image + libwebp

        if (!std::filesystem::exists(source)) {
            return std::unexpected(ConvertFailure{
                ConvertError::LoadFailed,
                "File not found: " + source.string()
            });
        }

        auto outputPath = buildOutputPath(source);

        // placeholder
        std::ofstream dummy(outputPath, std::ios::binary);
        if (!dummy) {
            return std::unexpected(ConvertFailure{
                ConvertError::WriteFailed,
                "Could not write to: " + outputPath.string()
            });
        }

        return outputPath;
    }
}