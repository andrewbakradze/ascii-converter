#include "ascii_converter.h"

#include <opencv2/core/mat.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <stdexcept>

namespace {

cv::Mat read_image(const std::filesystem::path &input) {




  cv::Mat image = cv::imread(input.string(), cv::IMREAD_COLOR);

  if (image.empty()) {
    throw std::runtime_error("Could not read image: " + input.string());
  }

  return image;
}

cv::Mat render_ascii(const cv::Mat &image,
                     const ascii_converter::RenderSettings &settings) {

  constexpr double detail_scale = 1;
  constexpr double detail_light = 1;

  if (image.empty() || image.dims != 2 || image.type() != CV_8UC3) {
    throw std::invalid_argument("Expected a non-empty BGR image");
  }
  // TODO: input validation

  const int cell_width = settings.cell_width * 4;
  const int cell_height = settings.cell_height * 4;
  const int max_columns = settings.max_columns;

  const int auto_columns = static_cast<int>(std::clamp(
      detail_scale * image.cols / cell_width,
      1.0,
      static_cast<double>(max_columns)
  ));

  const int columns = settings.columns.value_or(auto_columns);

  const double image_ratio = static_cast<double>(image.rows) / image.cols;
  const double cell_ratio = static_cast<double>(cell_width) / cell_height;
  const double row_count =
      std::max(1.0, std::floor(columns * image_ratio * cell_ratio));

  constexpr int max_size = std::numeric_limits<int>::max();
  if (columns > max_size / cell_width || row_count > max_size / cell_height) {
    throw std::invalid_argument("ASCII canvas is too large");
  }
  const int rows = static_cast<int>(row_count);

  cv::Mat cells;
  cv::resize(image, cells, cv::Size{columns, rows}, 0.0, 0.0, cv::INTER_LINEAR);

  cv::Mat brightness;
  cv::cvtColor(cells, brightness, cv::COLOR_BGR2GRAY);

  cells.convertTo(cells, -1, detail_light); // increasing brightness

  cv::Mat canvas(rows * cell_height, columns * cell_width, CV_8UC3,
                 cv::Scalar(0, 0, 0));

  const double font_scale =
      0.4 * std::min(cell_width / 10.0, cell_height / 20.0);

  const cv::Point origin{0, static_cast<int>(cell_height * 0.7)};

  constexpr std::string_view palette = "   ._-=+*!&#%$@";
  std::string glyph(1, ' ');

  for (int row = 0; row < rows; ++row) {
    for (int column = 0; column < columns; ++column) {
      const auto level = brightness.at<unsigned char>(row, column);
      const auto index = level * palette.size() / 256;
      const char symbol = palette[index];

      if (symbol == ' ') {
        continue;
      }

      glyph[0] = symbol;
      const cv::Vec3b color = cells.at<cv::Vec3b>(row, column);
      cv::Mat cell = canvas(cv::Rect{column * cell_width, row * cell_height,
                                    cell_width, cell_height});

      cv::putText(cell, glyph, origin, cv::FONT_HERSHEY_SIMPLEX, font_scale,
                  cv::Scalar(color[0], color[1], color[2]), 1, cv::LINE_AA);
    }
  }
  return canvas;
}

} // namespace

namespace ascii_converter {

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
