#include "types.hpp"
#include "ui.hpp"
#include "filesystem.hpp"
#include "converter.hpp"

#include <iostream>

int main() {
    ui::init();

    std::cout << "Not For You File Converter v0.1 -- build OK\n";
    std::cout << "All modules loaded: types, ui, filesystem, converter.\n";

    return 0;
}