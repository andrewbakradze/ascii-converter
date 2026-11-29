#include <iostream>
#include <exception>
#include <filesystem>
#include <string_view>

#include "ascii_converter.h"


namespace {

    void print_help() {
        std::cerr << "Usage:\n"
                  << "  ascii_converter image <input> <output>\n"
                  << "  ascii_converter video <input> <output>\n";
    }

    std::optional<ascii_converter::Mode> parse_mode(std::string_view text) {
        if (text == "image") {
            return ascii_converter::Mode::image;
        }
        if (text == "video") {
            return ascii_converter::Mode::video;
        }
        return std::nullopt;
    }

}  // namespace


int main(int argc, char* argv[]) {
    if (argc != 4) {
        print_help();
        return 2;
    }
    const std::string_view mode_text{argv[1]};
    const auto mode = parse_mode(mode_text);
    if (!mode) {
        std::cerr << "Unknown mode: " << mode_text << '\n';
        print_help();
        return EXIT_FAILURE;
    }
    try {
        const std::filesystem::path input{argv[2]};
        const std::filesystem::path output{argv[3]};
        ascii_converter::convert_to_ascii(*mode, input, output);
        std::cout << "Saved to " << output << '\n';
        return EXIT_SUCCESS;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return EXIT_FAILURE;
    }
}