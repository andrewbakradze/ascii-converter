#pragma once

#include <filesystem>


namespace ascii_converter {

    enum class Mode {
        image,
        video
    };

    void convert_image(const std::filesystem::path& input,
                       const std::filesystem::path& output);

    void convert_videos(const std::filesystem::path& input,
                       const std::filesystem::path& output);

    void convert_to_ascii(Mode mode,
                          const std::filesystem::path& input,
                          const std::filesystem::path& output);


}  // namespace ascii