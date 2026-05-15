#include "types.hpp"
#include "ui.hpp"
#include "filesystem.hpp"
#include "converter.hpp"

#include <iostream>

int main() {
    ui::init();

    AppState state;

    state.scan_directory = fs_util::defaultDirectory();
    std::cout << "\nThe default location to find files is:\n"
              << "  " << state.scan_directory.string() << "\n\n";

    if (ui::promptYesNo("Do you want to change it?", false)) {
        state.scan_directory = ui::promptValidDirectory();
    }

    // While loop allows for converting multiple files
    while (true) {
        state.found_files = fs_util::scanForPng(state.scan_directory, 3);

        if (state.found_files.empty()) {
            std::cout << "\n  No PNG files found in:\n"
                      << "  " << state.scan_directory.string() << "\n\n";

            if (ui::promptYesNo("Choose a different folder?", false)) {
                state.scan_directory = ui::promptValidDirectory();
                continue;
            }
            break;
        }

        // PNG specific. TODO
        std::cout << "Found " << state.found_files.size() << " PNG file(s):\n";
        ui::printFileList(state.found_files, state.scan_directory);

        int choice = ui::promptValidInt(
            "Select a file to convert:",
            1,
            static_cast<int>(state.found_files.size())
        );
        state.selected_file = state.found_files[static_cast<size_t>(choice - 1)];

        // Confirmed file
        std::string rel = std::filesystem::relative(
            state.selected_file, state.scan_directory
        ).string();

        if (!ui::promptYesNo("Convert \"" + rel + "\" to WebP lossless?", true)) {
            std::cout << "  Cancelled.\n";
            continue;
        }

        // Conversion
        auto result = converter::toWebP(state.selected_file);

        if (!result) {
            ui::printError(result.error().message);
            continue;
        }

        ui::printSuccess(*result, state.scan_directory);

        if (!ui::promptYesNo("Convert another file?", false)) {
            std::cout << "\nDone. Goodbye.\n\n";
            break;
        }
    }

    return 0;
}