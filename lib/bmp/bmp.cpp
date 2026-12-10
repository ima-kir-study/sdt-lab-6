#include "bmp.h"

#include <cmath>
#include <expected>
#include <fstream>
#include <iostream>
#include <string>

ImageBMP::ImageBMP(int32_t width, int32_t height) {
    width_ = width;
    height_ = height;
    bit_count_ = 24;
    pixels_.resize(width_ * height_);
}

std::expected<void, BMPErr> ImageBMP::read(const std::string& filename) {
    // Open file in binary mode for exact byte-level reading
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        return std::unexpected(BMPErr("can't open file: " + filename));
    }

    BITMAPFILEHEADER file_header;
    BITMAPINFOHEADER info_header;

    // Read file and info headers
    file.read((char*)(&file_header), sizeof(BITMAPFILEHEADER));
    file.read((char*)(&info_header), sizeof(BITMAPINFOHEADER));

    // Validate file integrity, "BM" signature, and uncompressed 24-bit format
    if (!file) {
        return std::unexpected(BMPErr{"file is corrupted: " + filename});
    }
    if (file_header.bfType != 0x4D42) {
        return std::unexpected(BMPErr{"file isn't BMP: " + filename});
    }
    if (info_header.biBitCount != 24 || info_header.biCompression != 0) {
        return std::unexpected(
            BMPErr{"file is compressed or not 24 bits: " + filename});
    }

    width_ = info_header.biWidth;
    height_ = std::abs(info_header.biHeight);
    bit_count_ = info_header.biBitCount;
    pixels_.resize(width_ * height_);

    file.seekg(file_header.bfOffBits);

    // Each row in a 24-bit BMP is padded with zeros to a multiple of 4 bytes
    int padding = (4 - (width_ * 3) % 4) % 4;

    // Positive biHeight indicates standard bottom-up row storage
    bool bottom_up = false;
    if (info_header.biHeight > 0) {
        bottom_up = true;
    }

    for (int32_t i = 0; i < height_; ++i) {
        // Flip row index when reading bottom-up images so pixels_ is stored
        // top-down
        int32_t row_ind = i;
        if (bottom_up) {
            row_ind = height_ - 1 - i;
        }

        for (int32_t ind = 0; ind < width_; ++ind) {
            Pixel pixel;
            file.read((char*)(&pixel), sizeof(Pixel));
            pixels_[row_ind * width_ + ind] = pixel;
        }

        // Skip row padding bytes at the end of each scanline
        if (padding > 0) {
            file.ignore(padding);
        }
    }

    return {};
}

std::expected<void, BMPErr> ImageBMP::write(const std::string& filename) {
    if (width_ <= 0 || height_ <= 0 || pixels_.empty()) {
        return std::unexpected(BMPErr{"BMPFile is empty"});
    }

    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        return std::unexpected(
            BMPErr{"can't create file for save: " + filename});
    }

    int padding = (4 - (width_ * 3) % 4) % 4;
    uint32_t rows = (width_ * 3 + padding);
    uint32_t image_size = rows * height_;

    BITMAPFILEHEADER file_header;
    BITMAPINFOHEADER info_header;

    file_header.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);
    file_header.bfSize = file_header.bfOffBits + image_size;

    // Set actual file size and pixel data offset
    info_header.biSize = sizeof(BITMAPINFOHEADER);
    info_header.biWidth = width_;
    info_header.biHeight = height_;
    info_header.biPlanes = 1;
    info_header.biBitCount = 24;
    info_header.biCompression = 0;
    info_header.biSizeImage = image_size;

    file.write((char*)(&file_header), sizeof(BITMAPFILEHEADER));
    file.write((char*)(&info_header), sizeof(BITMAPINFOHEADER));

    uint8_t pad[3] = {0, 0, 0};

    // Write rows in reverse order (bottom-up)
    for (int32_t row_ind = height_ - 1; row_ind >= 0; --row_ind) {
        for (int32_t col_ind = 0; col_ind < width_; ++col_ind) {
            Pixel pixel = pixels_[row_ind * width_ + col_ind];
            file.write((char*)(&pixel), sizeof(Pixel));
        }

        // Write zero padding bytes to align the row to a 4-byte boundary
        if (padding > 0) {
            file.write((char*)(pad), padding);
        }
    }

    if (!file.good()) {
        return std::unexpected(BMPErr{"file is not good"});
    }

    return {};
}

int32_t ImageBMP::getHeight() { return height_; }

int32_t ImageBMP::getWidth() { return width_; }

uint16_t ImageBMP::getBitCount() { return bit_count_; }

Pixel ImageBMP::getPixel(int32_t x, int32_t y) {
    return pixels_[y * width_ + x];
}

void ImageBMP::setPixel(int32_t x, int32_t y, const Pixel& color) {
    pixels_[y * width_ + x] = color;
}
