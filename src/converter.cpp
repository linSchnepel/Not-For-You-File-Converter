#include "converter.hpp"

#include <fstream>
#include <ctime>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <webp/encode.h>

namespace converter {
    namespace {
        // Custom deleters becuase RAII wrappers (stb/libwebp) do not use new/delete
        struct StbImageDeleter {
            void operator()(stbi_uc* p) const { stbi_image_free(p); }
        };
        using StbImagePtr = std::unique_ptr<stbi_uc[], StbImageDeleter>;

        struct WebPBufferDeleter {
            void operator()(uint8_t* p) const { WebPFree(p); }
        };
        using WebPBufferPtr = std::unique_ptr<uint8_t[], WebPBufferDeleter>;

        // Output path same folder as source, collision gets _UNIXTIMESTAMP
        std::filesystem::path buildOutputPath(const std::filesystem::path& source) {
            auto candidate = source.parent_path() / (source.stem().string() + ".webp"); // webp for now. TODO

            if (!std::filesystem::exists(candidate)) {
                return candidate;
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
        // Load PNG via stb_image, then transform to raw RGBA pixels
        int width    = 0;
        int height   = 0;
        int channels = 0;

        // Force RGBA regardless of source format
        StbImagePtr pixels(
            stbi_load(source.string().c_str(), &width, &height, &channels, 4)
        );

        if (!pixels) {
            return std::unexpected(ConvertFailure{
                ConvertError::LoadFailed,
                std::string("Could not read \"") + source.filename().string()
                    + "\": " + stbi_failure_reason()
            });
        }

        // Encode to WebP lossless in memory
        uint8_t* rawOutput = nullptr;

        size_t webpSize = WebPEncodeLosslessRGBA(
            pixels.get(),
            width,
            height,
            width * 4, // bytes per row (stride)
            &rawOutput
        );

        // Transfer raw pointer into RAII wrapper immediately
        WebPBufferPtr webpBuffer(rawOutput);

        if (webpSize == 0 || !webpBuffer) {
            return std::unexpected(ConvertFailure{
                ConvertError::EncodeFailed,
                std::string("WebP encoding failed for \"")
                    + source.filename().string() + "\"."
            });
        }

        // Write to disk
        auto outputPath = buildOutputPath(source);

        std::ofstream outFile(outputPath, std::ios::binary);
        if (!outFile) {
            return std::unexpected(ConvertFailure{
                ConvertError::WriteFailed,
                std::string("Could not open output file for writing: ")
                    + outputPath.string()
            });
        }

        outFile.write(
            reinterpret_cast<const char*>(webpBuffer.get()),
            static_cast<std::streamsize>(webpSize)
        );

        if (!outFile) {
            return std::unexpected(ConvertFailure{
                ConvertError::WriteFailed,
                std::string("Write failed (disk full?) for: ")
                    + outputPath.string()
            });
        }

        return outputPath;
    }

}