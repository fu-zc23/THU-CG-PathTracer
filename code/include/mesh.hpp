// 独立实现（在 PA1 框架上修改）
#ifndef MESH_H
#define MESH_H

#include <vector>
#include <float.h>
#include "object3d.hpp"
#include "triangle.hpp"
#include "Vector2f.h"
#include "Vector3f.h"

class AABB {
public:
    Vector3f min, max;
    AABB() {
        min = Vector3f(FLT_MAX, FLT_MAX, FLT_MAX);
        max = Vector3f(-FLT_MAX, -FLT_MAX, -FLT_MAX);
    }
    void expand(const Vector3f &p) {
        min = Vector3f(std::min(min.x(), p.x()), std::min(min.y(), p.y()), std::min(min.z(), p.z()));
        max = Vector3f(std::max(max.x(), p.x()), std::max(max.y(), p.y()), std::max(max.z(), p.z()));
    }
    bool intersect(const Ray &r, float tmin, float tmax) const {
        for (int i = 0; i < 3; i++) {
            float invD = 1.0f / r.getDirection()[i];
            float t0 = (min[i] - r.getOrigin()[i]) * invD;
            float t1 = (max[i] - r.getOrigin()[i]) * invD;
            if (invD < 0.0f) {
                std::swap(t0, t1);
            }
            tmin = std::max(t0, tmin);
            tmax = std::min(t1, tmax);
            if (tmax < tmin) {
                return false;
            }
        }
        return true;
    }
};

class BVHNode {
public:
    AABB bbox;
    BVHNode *left = nullptr, *right = nullptr;
    std::vector<int> triangleIndices;

    bool isLeaf() const {
        return !triangleIndices.empty();
    }

    ~BVHNode() {
        delete left;
        delete right;
    }
};

class Mesh : public Object3D {

public:
    Mesh(const char *filename, Material *m, const Vector3f &velocity);

    ~Mesh() override {
        delete bvhRoot;
    }

    struct TriangleIndex {
        TriangleIndex() {
            x[0] = 0; x[1] = 0; x[2] = 0;
        }
        int &operator[](const int i) { return x[i]; }
        // By Computer Graphics convention, counterclockwise winding is front face
        int x[3]{};
    };

    std::vector<Vector3f> v;      // 顶点
    std::vector<TriangleIndex> t, vtIndex; // 顶点索引、纹理索引
    std::vector<TriangleIndex> vnIndex; // 法线索引
    std::vector<Vector3f> n;      // 法线
    std::vector<Vector2f> vt;     // 点纹理
    std::vector<Vector3f> vn;     // 点法线

    bool intersect(const Ray &r, Hit &h, float tmin) override;
    void buildBVH();
    BVHNode* buildRecursive(const std::vector<int> &indices, int depth);
    bool intersectBVH(BVHNode *node, const Ray &ray, Hit &hit, float tmin);

private:
    // Normal can be used for light estimation
    AABB bbox;
    BVHNode *bvhRoot = nullptr;
    void computeNormal();
    Vector3f velocity;
    bool hasVT = false;
};

#endif
