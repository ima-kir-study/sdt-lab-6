#include "bmp.h"
#include <cmath>

bool ImageBMP::applyWatermark(ImageBMP& watermark) {
    int32_t watermark_width = watermark.getWidth();
    int32_t watermark_height = watermark.getHeight();

    if (watermark_width > getWidth() || watermark_height > getHeight()) {
        return false;
    }

    int32_t start_x = getWidth() - watermark_width;
    int32_t start_y = getHeight() - watermark_height;

    for(int32_t y = 0; y < watermark_height; ++y) {
        for(int32_t x = 0; x < watermark_width; ++x) {
            Pixel original_pixel = getPixel(start_x + x, start_y + y);
            Pixel watermark_pixel = watermark.getPixel(x, y);

            Pixel result;

            result.red = (uint8_t) (std::lround(
                original_pixel.red * (1 - kWatermarkAlpha) + 
                watermark_pixel.red * kWatermarkAlpha
            ));

            result.green = (uint8_t) (std::lround(
                original_pixel.green * (1 - kWatermarkAlpha) + 
                watermark_pixel.green * kWatermarkAlpha
            ));

            result.blue = (uint8_t) (std::lround(
                original_pixel.blue * (1 - kWatermarkAlpha) + 
                watermark_pixel.blue * kWatermarkAlpha
            ));

            setPixel(start_x + x, start_y + y, result);
        }
    }

    return true;
}