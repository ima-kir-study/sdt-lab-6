add_library(cli cli/cli.cpp cli/cli.h)
add_library(bmp bmp/bmp.cpp bmp/bmp.h)

target_include_directories(cli PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(bmp PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# target_link_directories(... PUBLIC ...)
