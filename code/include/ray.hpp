// 独立实现（在 PA1 框架上修改）
#ifndef RAY_H
#define RAY_H

#include <cmath>
#include <cassert>
#include <iostream>
#include <Vector3f.h>

class Ray {
public:

    Ray() = delete;
    Ray(const Vector3f &orig, const Vector3f &dir) {
        origin = orig;
        direction = dir;
    }

    Ray(const Ray &r) {
        origin = r.origin;
        direction = r.direction;
    }

    const Vector3f &getOrigin() const {
        return origin;
    }

    const Vector3f &getDirection() const {
        return direction;
    }

    Vector3f pointAtParameter(float t) const {
        return origin + direction * t;
    }

    Vector3f reflectDir(const Vector3f &normal) const {
        return (direction - 2 * Vector3f::dot(direction, normal) * normal).normalized();
    }

    Vector3f refractDir(const Vector3f &normal, float n) const {
        Vector3f I = direction.normalized();
        Vector3f N = normal.normalized();
        float cosi = -Vector3f::dot(I, N);

        float eta;
        if (cosi > 0) {
            eta = 1.0f / n;
        } else {
            N = -N;
            cosi = -cosi;
            eta = n;
        }

        float k = 1 - eta * eta * (1 - cosi * cosi);
        if (k < 0) {
            return Vector3f::ZERO;
        } else {
            return (eta * I + (eta * cosi - sqrtf(k)) * N).normalized();
        }
    }

private:

    Vector3f origin;
    Vector3f direction;

};

inline std::ostream &operator<<(std::ostream &os, const Ray &r) {
    os << "Ray <" << r.getOrigin() << ", " << r.getDirection() << ">";
    return os;
}


#endif // RAY_H
