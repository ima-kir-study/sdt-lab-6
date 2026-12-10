set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
add_executable(
    app
    main.cpp
)

target_link_libraries(app PUBLIC cli)
target_link_libraries(app PUBLIC bmp)
target_link_libraries(app PUBLIC watermark)

target_include_directories(app PUBLIC ${PROJECT_SOURCE_DIR})
target_compile_features(app PRIVATE cxx_std_23)

