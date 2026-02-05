// glossy 相关实现参考了 草履虫也能看懂的Cook-Torrance BRDF-知乎 (https://zhuanlan.zhihu.com/p/473834300) 和 基于物理的渲染：微平面理论(Cook-Torrance BRDF推导)-知乎 (https://zhuanlan.zhihu.com/p/152226698)
// GGX 重要性采样参考了 https://graphicyan.github.io/2021/04/17/Importance-Sampling/
#include "Cook-Torrance.hpp"

float D_GGX(const Vector3f &n, const Vector3f &h, float roughness) {
    float a = roughness * roughness;
    float NdotH = std::max(Vector3f::dot(n, h), 0.0f);
    float denom = NdotH * NdotH * (a * a - 1.0f) + 1.0f;
    return (a * a) / (M_PI * denom * denom);
}

Vector3f fresnelSchlick(float cosTheta, const Vector3f &F0) {
    return F0 + (Vector3f(1.0f) - F0) * pow(1.0f - cosTheta, 5.0f);
}

float G_Smith(const Vector3f &n, const Vector3f &v, const Vector3f &l, float roughness) {
    auto G1 = [&](const Vector3f &w) {
        float NdotW = std::max(Vector3f::dot(n, w), 0.0f);
        float k = (roughness + 1.0f) * (roughness + 1.0f) / 8.0f; // Schlick-GGX
        return NdotW / (NdotW * (1.0f - k) + k);
    };
    return G1(v) * G1(l);
}

Vector3f importanceSampleGGX(float roughness, const Vector3f &N) {
    float alpha = roughness * roughness;
    float u1 = getUniform01();
    float u2 = getUniform01();

    float phi = 2.0f * M_PI * u1;
    float cosTheta = sqrtf((1 - u2) / (1 + (alpha * alpha - 1) * u2));
    float sinTheta = sqrtf(1.0f - cosTheta * cosTheta);

    // 半程向量在局部空间
    Vector3f H_local = Vector3f(
        sinTheta * cosf(phi),
        sinTheta * sinf(phi),
        cosTheta
    );

    // 建立 TBN 坐标系（从 N 推出一个正交基）
    Vector3f tangent, bitangent;
    if (fabs(N.x()) > fabs(N.z()))
        tangent = Vector3f(-N.y(), N.x(), 0).normalized();
    else
        tangent = Vector3f(0, -N.z(), N.y()).normalized();
    bitangent = Vector3f::cross(N, tangent);

    // 从局部变换到世界
    Vector3f H = (tangent * H_local.x() +
                  bitangent * H_local.y() +
                  N * H_local.z()).normalized();
    return H;
}