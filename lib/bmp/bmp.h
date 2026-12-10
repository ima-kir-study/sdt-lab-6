#pragma once
#include <cstdint>
#include <expected>
#include <string>
#include <vector>

struct BMPErr {
    std::string Msg;
};

#pragma pack(push, 1)

// BMP file header (14 bytes)
struct BITMAPFILEHEADER {
    uint16_t bfType = 0x4D42;
    uint32_t bfSize = 0;
    uint16_t bfReserved1 = 0;
    uint16_t bfReserved2 = 0;
    uint32_t bfOffBits = 54;
};

// BMP file info header (40 bytes)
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

// Single pixel colors in right order
struct Pixel {
    uint8_t blue = 0;
    uint8_t green = 0;
    uint8_t red = 0;
};

class ImageBMP {
   public:
    ImageBMP() = default;
    ImageBMP(int32_t width, int32_t height);

    static const constexpr double kWatermarkAlpha = 0.3;

    // Loads a 24-bit BMP image from disk
    std::expected<void, BMPErr> read(const std::string& filename);

    // Saves the image to disk as a 24-bit BMP file
    std::expected<void, BMPErr> write(const std::string& filename);

    // Getters for image dimensions and bit depth
    int32_t getHeight() const;
    int32_t getWidth() const;
    uint16_t getBitCount() const;

    // Pixel access in top-down coordinates: (0, 0) is the top-left corner
    Pixel getPixel(int32_t x, int32_t y) const;
    void setPixel(int32_t x, int32_t y, const Pixel& color);

   private:
    int32_t width_ = 0;
    int32_t height_ = 0;
    uint16_t bit_count_ = 24;
    std::vector<Pixel> pixels_;
};
