# Checks that threads don't change the image:
#   cmake -S tests -B build-tests && cmake --build build-tests && ctest --test-dir build-tests
cmake_minimum_required(VERSION 3.21)
project(FractalTests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

enable_testing()
find_package(OpenMP REQUIRED)

set(SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/../Fractal Image Generator")
foreach(t render_plain render_threaded)
    add_executable(${t} render.cpp "${SOURCE}/FractalCreator.cpp" "${SOURCE}/Mandelbrot.cpp" "${SOURCE}/RGB.cpp" "${SOURCE}/ZoomList.cpp" "${SOURCE}/Bitmap.cpp")
    target_include_directories(${t} PRIVATE "${SOURCE}")
endforeach()
target_link_libraries(render_threaded PRIVATE OpenMP::OpenMP_CXX)

add_test(NAME threads_do_not_change_the_image
    COMMAND ${CMAKE_COMMAND} -DPLAIN=$<TARGET_FILE:render_plain> -DTHREADED=$<TARGET_FILE:render_threaded> -P ${CMAKE_CURRENT_SOURCE_DIR}/compare.cmake)
