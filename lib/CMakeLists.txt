add_library(cli cli/cli.cpp cli/cli.h)
add_library(bmp bmp/bmp.cpp bmp/bmp.h)
add_library(watermark watermark/watermark.cpp watermark/watermark.h)

target_include_directories(cli PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(bmp PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(watermark PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_directories(bmp PUBLIC watermark)
