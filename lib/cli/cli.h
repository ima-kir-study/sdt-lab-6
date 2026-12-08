#pragma once
#include <expected>
#include <filesystem>
#include <string>

struct CliErr {
    std::string Msg;
};

struct Config {
    std::filesystem::path PathToIn;
    std::filesystem::path PathToWatermark;
    std::filesystem::path PathToOut;
};

class Cli {
   public:
    static std::expected<Config, CliErr> ParseArgs(int argc, char** argv);
};
