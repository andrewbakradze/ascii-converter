#pragma once

#include <filesystem>
#include <optional>

namespace ascii_converter {

struct RenderSettings {
  int cell_width = 10;
  int cell_height = 20;
  int max_columns = 250;
  std::optional<int> columns;
};

constexpr int cell_width = 10;
constexpr int cell_height = 20;
constexpr int max_columns = 250;

enum class Mode { image, video };

void convert_image(const std::filesystem::path &input,
                   const std::filesystem::path &output, const RenderSettings& settings);

void convert_videos(const std::filesystem::path &input,
                    const std::filesystem::path &output, const RenderSettings& settings);

void convert_to_ascii(Mode mode, const std::filesystem::path &input,
                      const std::filesystem::path &output,
                      const RenderSettings &settings);

} // namespace ascii_converter