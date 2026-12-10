#pragma once
#include <cstdint>
#include <string>
#include <vector>

#pragma pack(push, 1)

struct BITMAPFILEHEADER {
    uint16_t bfType = 0x4D42;
    uint32_t bfSize = 0;
    uint16_t bfReserved1 = 0;
    uint16_t bfReserved2 = 0;
    uint32_t bfOffBits = 54;
};

struct BITMAPINFOHEADER {
    uint32_t biSize = 40;
    int32_t biWidth = 0;
    int32_t biHeight = 0;
    uint16_t biPlanes = 1;
    uint16_t biBitCount = 24;
    uint32_t biCompression = 0;
    uint32_t biSizeImage = 0;
    int32_t biXPelsPerMeter = 3780;
    int32_t biYPelsPerMeter = 3780;
    uint32_t biClrUsed = 0;
    uint32_t biClrImportant = 0;
};

#pragma pack(pop)


struct Pixel {
    uint8_t blue = 0;
    uint8_t green = 0;
    uint8_t red = 0;
};


class ImageBMP {
public:
    ImageBMP() = default;
    ImageBMP(int32_t width, int32_t height);

    bool read(const std::string& filename);

    bool write(const std::string& filename);

    int32_t getHeight();
    int32_t getWidth();
    uint16_t getBitCount();

    Pixel getPixel(int32_t x, int32_t y);
    void setPixel(int32_t x, int32_t y, const Pixel& color);

    // watermark

    bool applyWatermark(ImageBMP& watermark);
    
private:
    int32_t width_ = 0;
    int32_t height_ = 0;
    uint16_t bit_count_ = 24;
    std::vector<Pixel> pixels_;
    static constexpr double kWatermarkAlpha = 0.3;
};