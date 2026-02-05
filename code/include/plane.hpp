// 独立实现（在 PA1 框架上修改）
#ifndef PLANE_H
#define PLANE_H

#include "object3d.hpp"
#include <vecmath.h>
#include <cmath>

class Plane : public Object3D {
public:
    Plane() {
        this->normal = Vector3f::FORWARD;
        this->d = 0;
    }

    Plane(const Vector3f &normal, float d, Material *m) : Object3D(m) {
        this->normal = normal.normalized();
        this->d = d;
        if (normal.x() < 1e-3 && normal.z() < 1e-3)
            this->u_axis = Vector3f::RIGHT;
        else
            this->u_axis = Vector3f::cross(Vector3f::UP, normal).normalized();
        this->v_axis = Vector3f::cross(normal, u_axis).normalized();
    }

    ~Plane() override = default;

    bool intersect(const Ray &r, Hit &h, float tmin) override {
        float t;
        Vector3f R_d = r.getDirection();
        float denom = Vector3f::dot(normal, R_d);
        if (denom) {
            t = (d - Vector3f::dot(normal, r.getOrigin())) / denom;
            if (t > tmin && t < h.getT()) {
                h.set(t, material, normal);
                set_hit_color(h, r.pointAtParameter(t));
                return true;
            }
        }
        return false;
    }

    void set_hit_color(Hit &h, const Vector3f &position) override {
        if (material->getTexture()) {
            float u = Vector3f::dot(u_axis, position - d * normal) / 40;
            float v = Vector3f::dot(v_axis, position - d * normal) / 40;
            v = 1 - v;
            u = u - floor(u);
            v = v - floor(v);
            h.setColor(material->getTextureColor(Vector2f(u, v)));
        } else {
            h.setColor(material->getColor());
        }
    }

protected:
    Vector3f normal;
    Vector3f u_axis, v_axis;
    float d;
};

#endif //PLANE_H
		

