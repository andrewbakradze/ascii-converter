#include "ascii_converter.h"

namespace ascii_converter {

void convert_to_ascii(const std::string& mode, const std::filesystem::path &input,
                      const std::filesystem::path &output,
                      const RenderSettings &settings) {
  if (mode == "image") {
    convert_image(input, output, settings);
  } else if (mode == "video") {
    convert_videos(input, output, settings);
  } else {
    throw std::invalid_argument("Invalid mode: '" + mode + "'");
  }
}

} // namespace ascii_converter