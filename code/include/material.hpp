// 独立实现（在 PA1 框架上修改）
#ifndef MATERIAL_H
#define MATERIAL_H

#include <cassert>
#include <vecmath.h>

#include "ray.hpp"
#include "hit.hpp"
#include "texture.hpp"
#include <iostream>

// TODO: Implement Shade function that computes Phong introduced in class.
class Material {
public:

    explicit Material(const Vector3f &color = Vector3f::ZERO, const Vector3f &d_color = Vector3f::ZERO, const Vector3f &s_color = Vector3f::ZERO, float s = 0, float refractiveIndex = 1.0f, float reflectIntensity = 0.0f, float refractIntensity = 0.0f, 
                      const Vector3f &type = Vector3f(1, 0, 0), const Vector3f &emission = Vector3f::ZERO, bool glossy = false, float roughness = 0.0f, const Vector3f &F0 = Vector3f(0.04, 0.04, 0.04), const char *filename = "")
                      : color(color), diffuseColor(d_color), specularColor(s_color), shininess(s), refractiveIndex(refractiveIndex), reflectIntensity(reflectIntensity), refractIntensity(refractIntensity), emission(emission), glossy(glossy), roughness(roughness), F0(F0), texture(filename), hasTexture(strlen(filename) > 0) {
        if (type == Vector3f::ZERO) {
            this->type = Vector3f(1, 0, 0);
        } else if (type.length() > 1) {
            this->type = type.normalized();
        } else {
            this->type = type;
        }
    }

    virtual ~Material() = default;

    Vector3f getColor() const {
        return color;
    }

    virtual Vector3f getDiffuseColor() const {
        return diffuseColor;
    }

    float getRefractiveIndex() const {
        return refractiveIndex;
    }

    float getReflectIntensity() const {
        return reflectIntensity;
    }

    float getRefractIntensity() const {
        return refractIntensity;
    }

    Vector3f getType() const {
        return type;
    }

    Vector3f getEmission() const {
        return emission;
    }

    bool isGlossy() const {
        return glossy;
    }

    float getRoughness() const {
        return roughness;
    }

    Vector3f getF0() const {
        return F0;
    }

    bool getTexture() const {
        return hasTexture;
    }

    Vector3f getTextureColor(const Vector2f &uv) const {
        if (!hasTexture)
            return color;
        return texture.getColor(uv);
    }

    Vector3f Shade(const Ray &ray, const Vector3f &normal,
                   const Vector3f &dirToLight, const Vector3f &lightColor) {
        Vector3f shaded = Vector3f::ZERO;
        // 
        Vector3f N = normal.normalized();
        Vector3f L = dirToLight.normalized();
        Vector3f V = -ray.getDirection().normalized();
        Vector3f R = 2 * Vector3f::dot(N, L) * N - L;
        float diffuse = std::max(0.0f, Vector3f::dot(N, L));
        float specular = std::pow(std::max(0.0f, Vector3f::dot(R, V)), shininess);
        shaded = lightColor * (diffuse * diffuseColor + specular * specularColor);
        return shaded;
    }

protected:
    Vector3f color;
    Vector3f diffuseColor;
    Vector3f specularColor;
    float shininess;

    // 折射率
    float refractiveIndex;
    // 反射光强
    float reflectIntensity;
    // 折射光强
    float refractIntensity;
    Vector3f type;     // （漫反射，镜面反射, 折射）
    Vector3f emission;

    bool glossy;
    float roughness;
    Vector3f F0;
    Texture texture;
    bool hasTexture;
};


#endif // MATERIAL_H