#include "cli.h"

#include <expected>

namespace args_names {
constexpr const char kInShort = 'i';
constexpr const std::string kInLong = "input";

constexpr const char kWatermarkShort = 'w';
constexpr const std::string kWatermarkLong = "watermark";

constexpr const char kOutShort = 'o';
constexpr const std::string kOutLong = "output";
}  // namespace args_names

std::expected<Config, CliErr> Cli::ParseArgs(int argc, char** argv) {
    Config cfg{};
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg.rfind("--", 0) == 0) {
            std::string name = arg.substr(2);
            std::string val;
            bool has_val = false;

            std::size_t e = name.find('=');
            if (e != std::string::npos) {
                val = name.substr(e + 1);
                name = name.substr(0, e);
                has_val = true;
            }

            if (args_names::kInLong == name) {
                if (!has_val) {
                    if (i + 1 >= argc) {
                        return std::unexpected(
                            CliErr{"--input needs an argument"});
                    }
                    val = argv[++i];
                }
                cfg.PathToIn = std::filesystem::path(val);
            } else if (args_names::kWatermarkLong == name) {
                if (!has_val) {
                    if (i + 1 >= argc) {
                        return std::unexpected(
                            CliErr{"--watermark needs an argument"});
                    }
                    val = argv[++i];
                }
                cfg.PathToWatermark = std::filesystem::path(val);
            } else if (args_names::kOutLong == name) {
                if (!has_val) {
                    if (i + 1 >= argc) {
                        return std::unexpected(
                            CliErr{"--output needs an argument"});
                    }
                    val = argv[++i];
                }
                cfg.PathToOut = std::filesystem::path(val);
            } else {
                return std::unexpected(CliErr{"unknown argument"});
            }
        } else if (arg.size() == 2 && arg.rfind('-', 0) == 0) {
            char c = arg[1];
            switch (c) {
                case args_names::kInShort: {
                    if (i + 1 >= argc) {
                        return std::unexpected(CliErr{"-i needs an argument"});
                    }
                    cfg.PathToIn = std::filesystem::path(argv[++i]);
                    break;
                }
                case args_names::kWatermarkShort: {
                    if (i + 1 >= argc) {
                        return std::unexpected(CliErr{"-w needs an argument"});
                    }
                    cfg.PathToWatermark = std::filesystem::path(argv[++i]);
                    break;
                }
                case args_names::kOutShort: {
                    if (i + 1 >= argc) {
                        return std::unexpected(CliErr{"-o needs an argument"});
                    }
                    cfg.PathToOut = std::filesystem::path(argv[++i]);
                    break;
                }
                default: {
                    return std::unexpected(CliErr{"unknown argument"});
                }
            }
        }
    }
    return cfg;
}
