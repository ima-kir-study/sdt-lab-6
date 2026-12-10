#include "watermark.h"

#include <cmath>
#include <expected>

#include "bmp/bmp.h"

std::expected<void, WatermarkErr> Watermark::applyWatermark(
    ImageBMP& watermark) {
    int32_t watermark_width = watermark.getWidth();
    int32_t watermark_height = watermark.getHeight();

    if (watermark_width > watermark.getWidth() ||
        watermark_height > watermark.getHeight()) {
        return std::unexpected(
            WatermarkErr{"watermark is bigger than an image"});
    }

    int32_t start_x = watermark.getWidth() - watermark_width;
    int32_t start_y = watermark.getHeight() - watermark_height;

    for (int32_t y = 0; y < watermark_height; ++y) {
        for (int32_t x = 0; x < watermark_width; ++x) {
            Pixel original_pixel = watermark.getPixel(start_x + x, start_y + y);
            Pixel watermark_pixel = watermark.getPixel(x, y);

            Pixel result;

            result.blue = (uint8_t)(std::lround(
                original_pixel.blue * (1 - watermark.kWatermarkAlpha) +
                watermark_pixel.blue * watermark.kWatermarkAlpha));

            result.green = (uint8_t)(std::lround(
                original_pixel.green * (1 - watermark.kWatermarkAlpha) +
                watermark_pixel.green * watermark.kWatermarkAlpha));

            result.red = (uint8_t)(std::lround(
                original_pixel.red * (1 - watermark.kWatermarkAlpha) +
                watermark_pixel.red * watermark.kWatermarkAlpha));

            watermark.setPixel(start_x + x, start_y + y, result);
        }
    }

    return {};
}
