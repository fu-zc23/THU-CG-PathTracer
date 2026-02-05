#pragma once

#include <vecmath.h>
#include <cstring>

class Texture {
public:
    Texture() {};
    Texture(const char* filename);
    ~Texture();

    Vector3f getColor(const Vector2f &uv) const;
    Vector3f getColor(int u, int v) const;

private:
    unsigned char* data = nullptr;
    int width, height, channels;
};