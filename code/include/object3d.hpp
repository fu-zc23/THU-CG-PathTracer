// 独立实现（在 PA1 框架上修改）
#ifndef OBJECT3D_H
#define OBJECT3D_H

#include <vecmath.h>
#include "ray.hpp"
#include "hit.hpp"
#include "material.hpp"
#include "rng.hpp"

// Base class for all 3d entities.
class Object3D {
public:
    Object3D() : material(nullptr) {}

    virtual ~Object3D() = default;

    explicit Object3D(Material *material) {
        this->material = material;
    }

    // Intersect Ray with this object. If hit, store information in hit structure.
    virtual bool intersect(const Ray &r, Hit &h, float tmin) = 0;

    virtual void set_hit_color(Hit &h, const Vector3f &position)
    {
        if (material->getTexture())
        {
            h.setColor(Vector3f(1, 1, 1));
        }
        else
        {
            h.setColor(material->getColor());
        }
    }
protected:

    Material *material;
};

#endif

