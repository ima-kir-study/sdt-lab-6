add_library(cli cli/cli.cpp cli/cli.h)

target_include_directories(cli PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# target_link_directories(... PUBLIC ...)
