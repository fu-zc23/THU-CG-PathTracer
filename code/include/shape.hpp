// 独立实现
#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "object3d.hpp"
#include <vecmath.h>
#include <cmath>

class Circle : public Object3D {
public:
    Circle(const Vector3f &center, const Vector3f &normal, float radius, Material *material)
        : Object3D(material), center(center), normal(normal.normalized()), radius(radius) {}

    ~Circle() override = default;

    bool intersect(const Ray &r, Hit &h, float tmin) override {
        float denom = Vector3f::dot(normal, r.getDirection());
        if (fabs(denom) < 1e-6) return false; // parallel

        float t = Vector3f::dot(center - r.getOrigin(), normal) / denom;
        if (t < tmin || t >= h.getT()) return false;

        Vector3f pHit = r.pointAtParameter(t);
        if ((pHit - center).length() > radius) return false; // outside circle

        h.set(t, material, normal);
        return true;
    }

    const Vector3f& getCenter() const { return center; }
    const Vector3f& getNormal() const { return normal; }
    const Material& getMaterial() const { return *material; }
    float getRadius() const { return radius; }

protected:
    Vector3f center;
    Vector3f normal;
    float radius;
};

#endif