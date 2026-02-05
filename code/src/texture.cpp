// 参考了 https://github.com/zhanglbthu/THU2023Spring-CG-FinalProject/blob/main/code/src/texture.cpp
#define STB_IMAGE_IMPLEMENTATION
#include "texture.hpp"
#include "stb_image.h"
#include <iostream>

Texture::Texture(const char *filename) {
    if (strlen(filename) == 0)
        return;
    int width, height, channels;
    unsigned char *data = stbi_load(filename, &width, &height, &channels, 0);
    if (!data)
        std::cerr << "Failed to load texture: " << filename << std::endl;
    else {
        this->width = width;
        this->height = height;
        this->channels = channels;
        this->data = data;
        printf("Texture loaded: %s\n", filename);
    }
}

Texture::~Texture() {
    if (data)
        stbi_image_free(data);
}

Vector3f Texture::getColor(const Vector2f &uv) const {
    if (!data)
        return Vector3f(1, 1, 1);
    float x = uv.x() * width, y = uv.y() * height;
    int x1 = floor(x), y1 = floor(y);
    int x2 = ceil(x), y2 = ceil(y);
    float dx = x - x1, dy = y - y1;
    Vector3f c11 = getColor(x1, y1);
    Vector3f c12 = getColor(x1, y2);
    Vector3f c21 = getColor(x2, y1);
    Vector3f c22 = getColor(x2, y2);
    return (1 - dx) * (1 - dy) * c11 + (1 - dx) * dy * c12 + dx * (1 - dy) * c21 + dx * dy * c22;
}

Vector3f Texture::getColor(int x, int y) const {
    if (!data)
        return Vector3f(1, 1, 1);
    x = (x < 0) ? 0 : (x >= width) ? (width - 1) : x;
    y = (y < 0) ? 0 : (y >= height)? (height - 1) : y;
    int index = (y * width + x) * channels;
    float r = data[index + 0] / 255.0f;
    float g = data[index + 1] / 255.0f;
    float b = data[index + 2] / 255.0f;
    return Vector3f(r, g, b);
}