// 独立实现（在 PA1 框架上修改）
#ifndef LIGHT_H
#define LIGHT_H

#include <Vector3f.h>
#include <float.h>
#include "object3d.hpp"
#include "rng.hpp"
#include "shape.hpp"
#include "sphere.hpp"

class Light {
public:
    Light() = default;

    virtual ~Light() = default;

    virtual void getIllumination(const Vector3f &p, Vector3f &dir, Vector3f &col, Vector3f &lightPos) const = 0;

    virtual float pdf(const Vector3f &p, const Vector3f &dir) const = 0;
};


class DirectionalLight : public Light {
public:
    DirectionalLight() = delete;

    DirectionalLight(const Vector3f &d, const Vector3f &c) {
        direction = d.normalized();
        color = c;
    }

    ~DirectionalLight() override = default;

    ///@param p unsed in this function
    ///@param distanceToLight not well defined because it's not a point light
    void getIllumination(const Vector3f &p, Vector3f &dir, Vector3f &col, Vector3f &lightPos) const override {
        // the direction to the light is the opposite of the
        // direction of the directional light source
        dir = -direction;
        col = color;
        lightPos = Vector3f(FLT_MAX, FLT_MAX, FLT_MAX);
    }

    float pdf(const Vector3f &p, const Vector3f &dir) const override {
        return 0.0f;
    }

private:

    Vector3f direction;
    Vector3f color;

};

class PointLight : public Light {
public:
    PointLight() = delete;

    PointLight(const Vector3f &p, const Vector3f &c) {
        position = p;
        color = c;
    }

    ~PointLight() override = default;

    void getIllumination(const Vector3f &p, Vector3f &dir, Vector3f &col, Vector3f &lightPos) const override {
        // the direction to the light is the opposite of the
        // direction of the directional light source
        Vector3f diff = position - p;
        dir = diff.normalized();
        col = color / diff.squaredLength();
        lightPos = position;
    }

    float pdf(const Vector3f &p, const Vector3f &dir) const override {
        Vector3f diff = position - p;
        float distance2 = diff.squaredLength();
        float cosTheta = Vector3f::dot(-dir, diff.normalized());
        float area = 1;

        if (cosTheta <= 0) return 0.0f;
        return distance2 / (area * cosTheta + 1e-6f);
    }

private:

    Vector3f position;
    Vector3f color;

};

class DiskLight : public Light {
public:
    DiskLight() = delete;

    DiskLight(Circle* shape) : shape(shape) {
        emission = shape->getMaterial().getEmission();
    }

    void getIllumination(const Vector3f &p, Vector3f &dir, Vector3f &col, Vector3f &lightPos) const override {
        // 从圆盘均匀采样一点
        float r = shape->getRadius() * sqrt(getUniform01());
        float theta = 2 * M_PI * getUniform01();
        Vector3f localPos(r * cos(theta), r * sin(theta), 0);

        // 建立局部坐标系
        Vector3f N = shape->getNormal();
        Vector3f u = Vector3f::cross(N, Vector3f(1, 0, 0)).normalized();
        if (u.squaredLength() < 1e-4) u = Vector3f::cross(N, Vector3f(0, 1, 0)).normalized();
        Vector3f v = Vector3f::cross(N, u);

        // 转换到世界坐标
        Vector3f pos = shape->getCenter() + u * localPos.x() + v * localPos.y();
        lightPos = pos;

        Vector3f diff = pos - p;
        dir = diff.normalized();

        float distance2 = diff.squaredLength();
        float cosTheta = Vector3f::dot(-dir, N);
        float area = M_PI * shape->getRadius() * shape->getRadius();

        if (cosTheta <= 0) {
            col = Vector3f::ZERO;
        } else {
            // col = emission * cos(theta) / distance^2 / pdf
            // pdf = 1 / area -> col = emission * cos / distance^2 * area
            col = emission * area * cosTheta / distance2;
        }
    }

    float pdf(const Vector3f &p, const Vector3f &dir) const override {
        Ray ray(p, dir.normalized());
        Hit h;
        if (!shape->intersect(ray, h, 0)) return 0.0f;

        float distance2 = h.getT() * h.getT();
        float cosTheta = Vector3f::dot(-dir, shape->getNormal().normalized());

        if (cosTheta <= 0) return 0.0f;
        float area = M_PI * shape->getRadius() * shape->getRadius();
        return distance2 / (area * cosTheta + 1e-6f);
    }

private:
    Circle* shape;
    Vector3f emission;
};

class SphereLight : public Light {
public:
    SphereLight(Sphere* shape)
        : shape(shape), center(shape->getCenter()), radius(shape->getRadius()) {
        emission = shape->getMaterial()->getEmission();
    }

    void getIllumination(const Vector3f& p, Vector3f& dir, Vector3f& col, Vector3f& lightPos) const override {
        // 球面均匀采样一点
        float u = getUniform01();
        float v = getUniform01();
        float theta = 2 * M_PI * u;
        float phi = acos(1 - 2 * v);

        Vector3f localPoint(
            sin(phi) * cos(theta),
            sin(phi) * sin(theta),
            cos(phi)
        );
        Vector3f samplePoint = center + radius * localPoint;
        lightPos = samplePoint;

        Vector3f diff = samplePoint - p;
        dir = diff.normalized();
        float distance2 = diff.squaredLength();

        float cosTheta = Vector3f::dot(-dir, localPoint); // localPoint 就是球面法线
        float area = 4 * M_PI * radius * radius;

        if (cosTheta <= 0) {
            col = Vector3f::ZERO;
        } else {
            col = emission * area * cosTheta / distance2;
        }
    }

    float pdf(const Vector3f &p, const Vector3f &dir) const override {
        Ray ray(p, dir.normalized());
        Hit h;
        if (!shape->intersect(ray, h, 0)) return 0.0f;

        float distance2 = h.getT() * h.getT();
        Vector3f n = (ray.pointAtParameter(h.getT()) - center).normalized(); // 命中点法线
        float cosTheta = Vector3f::dot(-dir, n);
        if (cosTheta <= 0) return 0.0f;

        float area = 4.0f * M_PI * radius * radius;
        return distance2 / (area * cosTheta + 1e-6f);
    }

private:
    Sphere* shape;
    Vector3f emission;
    Vector3f center;
    float radius;
};

#endif // LIGHT_H
