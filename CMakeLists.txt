cmake_minimum_required(VERSION 4.2)
project(ascii_converter)

set(CMAKE_CXX_STANDARD 23)

find_package(OpenCV REQUIRED COMPONENTS core imgproc videoio imgcodecs)

add_executable(ascii_converter
        src/main.cpp
        src/ascii_converter.cpp
        src/ascii_image_converter.cpp
        src/ascii_video_converter.cpp
)

target_include_directories(ascii_converter PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(ascii_converter PRIVATE ${OpenCV_LIBS})

