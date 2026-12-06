#pragma once

#include <filesystem>
#include <optional>
#include <opencv2/core.hpp>

namespace ascii_converter {

struct RenderSettings {
  int cell_width = 10;
  int cell_height = 20;
  int max_columns = 250;
  std::optional<int> columns;
  double detail_scale = 10.0;
};

cv::Mat render_ascii(const cv::Mat &image, const RenderSettings &settings);

void convert_image(const std::filesystem::path &input,
                   const std::filesystem::path &output,
                   const RenderSettings &settings);

void convert_videos(const std::filesystem::path &input,
                    const std::filesystem::path &output,
                    const RenderSettings &settings);

void convert_to_ascii(const std::string& mode, const std::filesystem::path &input,
                      const std::filesystem::path &output,
                      const RenderSettings &settings);

} // namespace ascii_converter
