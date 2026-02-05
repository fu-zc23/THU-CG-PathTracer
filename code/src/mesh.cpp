// 独立实现（在 PA1 框架上修改）
#include "mesh.hpp"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <utility>
#include <sstream>

void Mesh::buildBVH() {
    std::vector<int> all_indices(t.size());
    for (int i = 0; i < (int) t.size(); ++i) {
        all_indices[i] = i;
    }
    bvhRoot = buildRecursive(all_indices, 0);
}

BVHNode* Mesh::buildRecursive(const std::vector<int> &indices, int depth) {
    BVHNode *node = new BVHNode();

    // 构造包围盒
    for (int i : indices) {
        TriangleIndex tri = t[i];
        node->bbox.expand(v[tri[0]]);
        node->bbox.expand(v[tri[1]]);
        node->bbox.expand(v[tri[2]]);
    }

    // 递归终止条件
    if (indices.size() <= 4 || depth > 20) {
        node->triangleIndices = indices;
        return node;
    }

    // 选择最长轴
    Vector3f extent = node->bbox.max - node->bbox.min;
    int axis = extent[0] > extent[1] ? (extent[0] > extent[2] ? 0 : 2)
                                     : (extent[1] > extent[2] ? 1 : 2);

    // 以中心排序
    std::vector<std::pair<int, float>> sorted;
    for (int i : indices) {
        TriangleIndex tri = t[i];
        float center = (v[tri[0]][axis] + v[tri[1]][axis] + v[tri[2]][axis]) / 3.0f;
        sorted.emplace_back(i, center);
    }
    std::sort(sorted.begin(), sorted.end(),
              [](const auto &a, const auto &b) { return a.second < b.second; });

    std::vector<int> left_indices, right_indices;
    for (int i = 0; i < (int)sorted.size(); ++i) {
        if (i < sorted.size() / 2)
            left_indices.push_back(sorted[i].first);
        else
            right_indices.push_back(sorted[i].first);
    }

    node->left = buildRecursive(left_indices, depth + 1);
    node->right = buildRecursive(right_indices, depth + 1);
    return node;
}

bool Mesh::intersect(const Ray &r, Hit &h, float tmin) {

    // Optional: Change this brute force method into a faster one.
    // bool result = false;
    // for (int triId = 0; triId < (int) t.size(); ++triId) {
    //     TriangleIndex& triIndex = t[triId];
    //     Triangle triangle(v[triIndex[0]],
    //                       v[triIndex[1]], v[triIndex[2]], material);
    //     triangle.normal = n[triId];
    //     result |= triangle.intersect(r, h, tmin);
    // }
    // return result;
    Vector3f origin = r.getOrigin();
    if (velocity.length() > 0.001f)
        origin -= velocity * getUniform01();
    Ray ray(origin, r.getDirection());
    return intersectBVH(bvhRoot, ray, h, tmin);
}

bool Mesh::intersectBVH(BVHNode *node, const Ray &ray, Hit &hit, float tmin) {
    if (!node->bbox.intersect(ray, tmin, hit.getT()))
        return false;

    bool result = false;
    if (node->isLeaf()) {
        for (int i : node->triangleIndices) {
            TriangleIndex& tri = t[i];
            Triangle triangle(v[tri[0]], v[tri[1]], v[tri[2]], material);
            triangle.normal = n[i];
            if (hasVT) {
                TriangleIndex& vtt = vtIndex[i];
                TriangleIndex& vnn = vnIndex[i];
                triangle.set_vt(vt[vtt[0]], vt[vtt[1]], vt[vtt[2]]);
                triangle.set_vn(vn[vnn[0]], vn[vnn[1]], vn[vnn[2]]);
            }
            result |= triangle.intersect(ray, hit, tmin);
        }
    } else {
        bool hitLeft = intersectBVH(node->left, ray, hit, tmin);
        bool hitRight = intersectBVH(node->right, ray, hit, tmin);
        result = hitLeft || hitRight;
    }
    return result;
}

Mesh::Mesh(const char *filename, Material *material,  const Vector3f &velocity) : Object3D(material), velocity(velocity) {

    // Optional: Use tiny obj loader to replace this simple one.
    std::ifstream f;
    f.open(filename);
    if (!f.is_open()) {
        std::cout << "Cannot open " << filename << "\n";
        return;
    }
    std::string line;
    std::string vTok("v");
    std::string fTok("f");
    std::string texTok("vt");
    std::string vnTok("vn");
    char bslash = '/', space = ' ';
    std::string tok;
    int texID;
    while (true) {
        std::getline(f, line);
        if (f.eof()) {
            break;
        }
        if (line.size() < 3) {
            continue;
        }
        if (line.at(0) == '#') {
            continue;
        }
        std::stringstream ss(line);
        ss >> tok;
        if (tok == vTok) {
            Vector3f vec;
            ss >> vec[0] >> vec[1] >> vec[2];
            v.push_back(vec);
        } else if (tok == fTok) {
            if (line.find(bslash) != std::string::npos) {
                hasVT = true;
                std::replace(line.begin(), line.end(), bslash, space);
                std::stringstream facess(line);
                TriangleIndex trig, vtt, vnn;
                facess >> tok;
                for (int ii = 0; ii < 3; ii++) {
                    facess >> trig[ii] >> vtt[ii] >> vnn[ii];
                    trig[ii] = (trig[ii] < 0) ? (int) v.size() + trig[ii] : trig[ii] - 1;
                    vtt[ii] = (vtt[ii] < 0) ? (int) vt.size() + vtt[ii] : vtt[ii] - 1;
                    vnn[ii] = (vnn[ii] < 0) ? (int) vn.size() + vnn[ii] : vnn[ii] - 1;
                }
                t.push_back(trig);
                vtIndex.push_back(vtt);
                vnIndex.push_back(vnn);
            } else {
                TriangleIndex trig;
                for (int ii = 0; ii < 3; ii++) {
                    ss >> trig[ii];
                    trig[ii] = (trig[ii] < 0) ? (int) v.size() + trig[ii] : trig[ii] - 1;
                }
                t.push_back(trig);
            }
        } else if (tok == texTok) {
            Vector2f texcoord;
            ss >> texcoord[0];
            ss >> texcoord[1];
            vt.push_back(texcoord);
        } else if (tok == vnTok) {
            Vector3f normal;
            ss >> normal[0] >> normal[1] >> normal[2];
            vn.push_back(normal);
        }
    }
    computeNormal();
    buildBVH();

    f.close();
}

void Mesh::computeNormal() {
    n.resize(t.size());
    for (int triId = 0; triId < (int) t.size(); ++triId) {
        TriangleIndex& triIndex = t[triId];
        Vector3f a = v[triIndex[1]] - v[triIndex[0]];
        Vector3f b = v[triIndex[2]] - v[triIndex[0]];
        b = Vector3f::cross(a, b);
        n[triId] = b / b.length();
    }
}
