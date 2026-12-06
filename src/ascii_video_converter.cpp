#include "ascii_converter.h"

#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>
#include <stdexcept>

namespace ascii_converter {

void convert_videos(const std::filesystem::path &input,
                    const std::filesystem::path &output,
                    const RenderSettings &settings) {
  cv::VideoCapture video(input.string());
  cv::Mat frame;
  if (std::filesystem::exists(output) &&
      std::filesystem::equivalent(input, output)) {
    throw std::invalid_argument("Input and output must be different files");
  }
  cv::VideoWriter writer;
  while (video.read(frame)) {
    cv::Mat rendered = render_ascii(frame, settings);
    if (!writer.isOpened() &&
        !writer.open(output.string(),
                     cv::VideoWriter::fourcc('m', 'p', '4', 'v'),
                     video.get(cv::CAP_PROP_FPS), rendered.size())) {
      throw std::runtime_error("Could not open video for writing: " +
                               output.string());
    }
    writer.write(rendered);
  }
}

} // namespace ascii_converter
