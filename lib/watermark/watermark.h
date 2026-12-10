#pragma once
#include <expected>
#include <string>

#include "bmp/bmp.h"

struct WatermarkErr {
    std::string Msg;
};

class Watermark {
   public:
    std::expected<void, WatermarkErr> applyWatermark(ImageBMP& in,
                                                     ImageBMP& watermark);
};
