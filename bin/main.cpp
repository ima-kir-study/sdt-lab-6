#include <iostream>

#include "lib/bmp/bmp.h"
#include "lib/cli/cli.h"
#include "lib/watermark/watermark.h"

int main(int argc, char** argv) {
    Cli cli;
    ImageBMP in;
    ImageBMP wm;
    Watermark watermark;

    auto cfg = cli.ParseArgs(argc, argv);
    if (!cfg) {
        std::cerr << cfg.error().Msg << "\n";
        return 1;
    }

    if (auto r = in.read(cfg->PathToIn); !r) {
        std::cerr << r.error().Msg << "\n";
        return 1;
    }

    if (auto r = wm.read(cfg->PathToWatermark); !r) {
        std::cerr << r.error().Msg << "\n";
        return 1;
    }

    if (auto r = watermark.applyWatermark(in, wm); !r) {
        std::cerr << r.error().Msg << "\n";
        return 1;
    }

    if (auto r = in.write(cfg->PathToOut); !r) {
        std::cerr << r.error().Msg << "\n";
        return 1;
    }

    return 0;
}

