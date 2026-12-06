#include "ascii_converter.h"

namespace ascii_converter {

void convert_to_ascii(Mode mode, const std::filesystem::path &input,
                      const std::filesystem::path &output,
                      const RenderSettings &settings) {
  switch (mode) {
  case Mode::image:
    convert_image(input, output, settings);
    break;
  case Mode::video:
    convert_videos(input, output, settings);
    break;
  }
}

} // namespace ascii_converter