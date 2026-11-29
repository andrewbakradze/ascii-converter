#include "ascii_converter.h"


#include <opencv2/imgcodecs.hpp>
#include <stdexcept>

namespace {

    cv::Mat read_image(const std::filesystem::path& input) {
        cv::Mat image = cv::imread(input.string(), cv::IMREAD_COLOR);

        if (image.empty()) {
            throw std::runtime_error("Could not read image: " + input.string());
        }

        return image;
    }

}

namespace ascii_converter {

    void convert_image(const std::filesystem::path&,
                       const std::filesystem::path&) {
        throw std::logic_error("Image conversion is not implemented yet");
    }

}
