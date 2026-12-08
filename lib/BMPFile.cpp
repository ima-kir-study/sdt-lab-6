#include "BMPFile.h"
#include <fstream>
#include <iostream>
#include <cmath>

ImageBMP::ImageBMP(int32_t width, int32_t height) {
    width_ = width;
    height_ = height;
    bit_count_ = 24;
    pixels_.resize(width_ * height_);
}


bool ImageBMP::read(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Can't open file " << filename <<  std::endl;
        return false;
    }

    BITMAPFILEHEADER file_header;
    BITMAPINFOHEADER info_header;

    file.read((char*)(&file_header), sizeof(BITMAPFILEHEADER));
    file.read((char*)(&info_header), sizeof(BITMAPINFOHEADER));

    if (!file) {
        std::cerr << "File is corrupted " << filename << std::endl;
        return false;
    }
    if (file_header.bfType != 0x4D42) {
        std::cerr << "File isn't BMP" << filename << std::endl;
        return false;
    }
    if (info_header.biBitCount != 24 || info_header.biCompression != 0) {
        std::cerr << "File is compressed or not 24 bits " << filename << std::endl;
        return false;
    }

    width_ = info_header.biWidth;
    height_ = std::abs(info_header.biHeight);
    bit_count_ = info_header.biBitCount;
    pixels_.resize(width_ * height_);

    file.seekg(file_header.bfOffBits);

    int padding = (4 - (width_ * 3) % 4) % 4;
    bool bottom_up = false;
    if (info_header.biHeight > 0) {
        bottom_up = true;
    }

    for (int32_t i = 0; i < height_; ++ i) {
        int32_t row_ind = i;
        if (bottom_up) {
            row_ind = height_ - 1 - i;
        }

        for (int32_t ind = 0; ind < width_; ++ ind) {
            Pixel pixel;
            file.read((char*)(&pixel), sizeof(Pixel));
            pixels_[row_ind * width_ + ind] = pixel;
        }

        if (padding > 0) {
            file.ignore(padding);
        }
    }

    return true;
}
