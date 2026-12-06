#include "ascii_converter.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <stdexcept>
#include <string>
#include <string_view>

namespace {

cv::Mat read_image(const std::filesystem::path &input) {
  cv::Mat image = cv::imread(input.string(), cv::IMREAD_COLOR);

  if (image.empty()) {
    throw std::runtime_error("Could not read image: " + input.string());
  }

  return image;
}

} // namespace

namespace ascii_converter {

cv::Mat render_ascii(const cv::Mat &image, const RenderSettings &settings) {
  if (image.empty() || image.dims != 2 || image.type() != CV_8UC3) {
    throw std::invalid_argument("Expected a non-empty BGR image");
  }
  if (settings.cell_width <= 0 || settings.cell_height <= 0 ||
      settings.max_columns <= 0 ||
      (settings.columns && *settings.columns <= 0) ||
      settings.detail_scale <= 0 || !std::isfinite(settings.detail_scale)) {
    throw std::invalid_argument("Render settings must be positive and finite");
  }

  const int auto_columns = static_cast<int>(
      std::clamp(settings.detail_scale * image.cols / settings.cell_width, 1.0,
                 static_cast<double>(settings.max_columns)));

  const int columns = settings.columns.value_or(auto_columns);

  const double image_ratio = static_cast<double>(image.rows) / image.cols;
  const double cell_ratio =
      static_cast<double>(settings.cell_width) / settings.cell_height;
  const double row_count =
      std::max(1.0, std::floor(columns * image_ratio * cell_ratio));

  constexpr int max_size = std::numeric_limits<int>::max();
  if (columns > max_size / settings.cell_width ||
      row_count > max_size / settings.cell_height) {
    throw std::invalid_argument("ASCII canvas is too large");
  }
  const int rows = static_cast<int>(row_count);

  cv::Mat cells;
  cv::resize(image, cells, cv::Size{columns, rows}, 0.0, 0.0, cv::INTER_LINEAR);

  cv::Mat brightness;
  cv::cvtColor(cells, brightness, cv::COLOR_BGR2GRAY);

  double max_brightness = 0;
  cv::minMaxLoc(brightness, nullptr, &max_brightness);
  const int max_level = std::max(1, static_cast<int>(max_brightness));

  cv::Mat canvas(rows * settings.cell_height, columns * settings.cell_width,
                 CV_8UC3, cv::Scalar(0, 0, 0));

  const double font_scale =
      0.4 * std::min(settings.cell_width / 10.0, settings.cell_height / 20.0);

  const cv::Point origin{0, static_cast<int>(settings.cell_height * 0.7)};

  constexpr std::string_view palette = ".,:~_*r/jtxYoV9K#OD&BWM@";
  std::string glyph(1, ' ');

  for (int row = 0; row < rows; ++row) {
    for (int column = 0; column < columns; ++column) {
      const int level = brightness.at<unsigned char>(row, column);
      const int normalized_level = level * 255 / max_level;
      const auto index = normalized_level * palette.size() / 256;
      const char symbol = palette[index];

      if (symbol == ' ') {
        continue;
      }

      glyph[0] = symbol;
      const cv::Vec3b color = cells.at<cv::Vec3b>(row, column);
      cv::Mat cell = canvas(
          cv::Rect{column * settings.cell_width, row * settings.cell_height,
                   settings.cell_width, settings.cell_height});

      cv::putText(cell, glyph, origin, cv::FONT_HERSHEY_SIMPLEX, font_scale,
                  cv::Scalar(color[0], color[1], color[2]), 1, cv::LINE_AA);
    }
  }
  return canvas;
}

void convert_image(const std::filesystem::path &input,
                   const std::filesystem::path &output,
                   const RenderSettings &settings) {
  const cv::Mat image = read_image(input);
  const cv::Mat result = render_ascii(image, settings);

  if (!cv::imwrite(output.string(), result)) {
    throw std::runtime_error("Could not save image: " + output.string());
  }
}

} // namespace ascii_converter
