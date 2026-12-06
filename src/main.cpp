#include <cstdlib>
#include <exception>
#include <filesystem>
#include <iostream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>

#include "ascii_converter.h"

namespace {

void print_help(std::ostream &out) {
  constexpr ascii_converter::RenderSettings defaults;
  out << "Usage:\n"
      << "  ascii_converter image <input> <output> [options]\n"
      << "  ascii_converter video <input> <output> [options]\n"
      << "  ascii_converter [image|video] --help\n\n"
      << "Render options (use --flag value or --flag=value):\n"
      << "  --cell-width <px>      Character cell width (default: "
      << defaults.cell_width << ")\n"
      << "  --cell-height <px>     Character cell height (default: "
      << defaults.cell_height << ")\n"
      << "  --columns <n>          Set the number of columns explicitly\n"
      << "  --max-columns <n>      Cap automatic columns (default: "
      << defaults.max_columns << ")\n"
      << "  --detail-scale <x>     Scale automatic columns (default: "
      << defaults.detail_scale << ")\n";
}

template <typename Number>
Number parse_positive(std::string_view flag, std::string_view value) {
  if (value.empty()) {
    throw std::invalid_argument("Missing value for " + std::string{flag});
  }
  std::istringstream input{std::string{value}};
  Number number;
  input >> number;
  if (input && input.eof() && number > 0) {
    return number;
  }
  throw std::invalid_argument("Invalid value for " + std::string{flag} + ": '" +
                              std::string{value} + "'");
}

ascii_converter::RenderSettings parse_render_settings(int argc, char *argv[]) {
  ascii_converter::RenderSettings settings;

  for (int index = 4; index < argc; ++index) {
    std::string_view argument{argv[index]};
    auto separator = argument.find('=');
    auto flag = argument.substr(0, separator);
    std::string_view value;

    if (separator != std::string_view::npos) {
      value = argument.substr(separator + 1);
    } else if (index + 1 < argc &&
               !std::string_view{argv[index + 1]}.starts_with("--")) {
      value = argv[++index];
    }

    if (flag == "--cell-width") {
      settings.cell_width = parse_positive<int>(flag, value);
    } else if (flag == "--cell-height") {
      settings.cell_height = parse_positive<int>(flag, value);
    } else if (flag == "--columns") {
      settings.columns = parse_positive<int>(flag, value);
    } else if (flag == "--max-columns") {
      settings.max_columns = parse_positive<int>(flag, value);
    } else if (flag == "--detail-scale") {
      settings.detail_scale = parse_positive<double>(flag, value);
    } else {
      throw std::invalid_argument("Unknown option: " + std::string{flag});
    }
  }
  return settings;
}

} // namespace

int main(int argc, char *argv[]) {
  if (argc < 4) {
    print_help(std::cerr);
    return EXIT_FAILURE;
  }
  const std::string mode{argv[1]};
  if (mode != "video" && mode != "image") {
    std::cerr << "Unknown mode: " << mode << '\n';
    print_help(std::cerr);
    return EXIT_FAILURE;
  }
  try {
    std::filesystem::path input{argv[2]};
    std::filesystem::path output{argv[3]};
    auto settings = parse_render_settings(argc, argv);
    ascii_converter::convert_to_ascii(mode, input, output, settings);
    std::cout << "Saved to " << output << '\n';
    return EXIT_SUCCESS;
  } catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return EXIT_FAILURE;
  }
}
