// get_hit_color 函数参考了 https://github.com/zhanglbthu/THU2023Spring-CG-FinalProject/blob/main/code/include/sphere.hpp
#ifndef SPHERE_H
#define SPHERE_H

#include "object3d.hpp"
#include <vecmath.h>
#include <cmath>

// TODO: Implement functions and add more fields as necessary

class Sphere : public Object3D {
public:
    Sphere() {
        // unit ball at the center
        center = Vector3f::ZERO;
        radius = 1.0f;
        velocity = Vector3f::ZERO;
    }

    Sphere(const Vector3f &center, float radius, Material *material, const Vector3f &velocity) : Object3D(material), center(center), radius(radius), velocity(velocity) {}

    ~Sphere() override = default;

    bool intersect(const Ray &r, Hit &h, float tmin) override {
        //
        Vector3f o = r.getOrigin();
        if (velocity.length() > 0.001f)
            o -= getUniform01() * velocity;
        Vector3f l = - o + center;
        Vector3f dir = r.getDirection().normalized();
        float t_p = Vector3f::dot(l, dir);
        float squared_radius = radius * radius;
        
        if (l.squaredLength() < squared_radius) {
            float t = t_p + sqrtf(squared_radius - l.squaredLength() + t_p * t_p);
            if (t > tmin && t < h.getT()) {
                Vector3f normal = l - dir * t;
                normal = normal.normalized();
                Vector3f p = r.pointAtParameter(t);
                h.set(t, material, normal);
                set_hit_color(h, p);
                return true;
            }
            return false;
        }
        else if (l.squaredLength() > squared_radius) {
            if (t_p < 0) {
                return false;
            }
            float squared_d = l.squaredLength() - t_p * t_p;
            if (squared_d > squared_radius) {
                return false;
            }
            float t = t_p - sqrtf(squared_radius - squared_d);
            if (t > tmin && t < h.getT()) {
                Vector3f normal = r.getDirection().normalized() * t - l;
                normal = normal.normalized();
                Vector3f p = r.pointAtParameter(t);
                h.set(t, material, normal);
                set_hit_color(h, p);
                return true;
            }
            return false;
        }
        return false;
    }

    void set_hit_color(Hit &h, const Vector3f &position) override {
        if (material->getTexture()) {
            Vector3f p = position - center;
            float u = 0.5f + atan2(p.x(), p.z()) / (2.0f * M_PI);
            float v = 0.5f - asin(p.y() / radius) / M_PI;
            h.setColor(material->getTextureColor(Vector2f(u, v)));
        } else {
            h.setColor(material->getColor());
        }
    }

    Vector3f getCenter() const {
        return center;
    }

    float getRadius() const {
        return radius;
    }

    Material *getMaterial() const {
        return material;
    }

protected:
    Vector3f center;
    float radius;
    Vector3f velocity;
};


#endif
