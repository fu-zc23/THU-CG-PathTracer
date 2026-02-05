// 在半球采样参考了 smallpt (https://github.com/matt77hias/cpp-smallpt/blob/master/cpp-smallpt/cpp-smallpt/src/sampling.hpp)
// glossy 相关实现参考了 草履虫也能看懂的Cook-Torrance BRDF-知乎 (https://zhuanlan.zhihu.com/p/473834300) 和 基于物理的渲染：微平面理论(Cook-Torrance BRDF推导)-知乎 (https://zhuanlan.zhihu.com/p/152226698)
#include "path_tracer.hpp"

const float EPSILON = 1e-3f;

bool russianRoulette(double survival_probability) {
    return getUniform01() < survival_probability;
}

Vector3f uniformHemisphereSample(const Vector3f &normal) {
    float u1 = getUniform01();
    float u2 = getUniform01();

    float r = sqrt(1.0f - u1 * u1);
    float phi = 2.0f * M_PI * u2;

    Vector3f localSample(r * cos(phi), r * sin(phi), u1); // z-up hemisphere

    // 构建正交基（z = normal）
    Vector3f w = normal;
    Vector3f u = Vector3f::cross((fabs(w.x()) > 0.1f ? Vector3f(0, 1, 0) : Vector3f(1, 0, 0)), w).normalized();
    Vector3f v = Vector3f::cross(w, u);

    // 局部 -> 世界
    Vector3f worldDir = (u * localSample.x()) + (v * localSample.y()) + (w * localSample.z());
    return worldDir.normalized();
}

Vector3f cosineWeightedHemisphereSample(const Vector3f &normal) {
    // u1, u2 ∈ [0,1)
    float u1 = getUniform01();
    float u2 = getUniform01();
    // 余弦加权采样
    float sin_theta = sqrt(u1);
    float cos_theta = sqrt(1.0f - u1);
    float phi = 2.0f * M_PI * u2;
    Vector3f localSample(sin_theta * cos(phi), sin_theta * sin(phi), cos_theta);

    // 构造正交基
    Vector3f w = normal.normalized();
    Vector3f u = Vector3f::cross((fabs(w.x()) > 0.1f ? Vector3f(0,1,0) : Vector3f(1,0,0)), w).normalized();
    Vector3f v = Vector3f::cross(w, u);
    Vector3f worldDir = (u * localSample.x()) + (v * localSample.y()) + (w * localSample.z());
    return worldDir.normalized();
}

float computeTransmittance(const Vector3f &origin, const Vector3f &target, const SceneParser &parser) {
    Vector3f dir = target - origin;
    float maxDist = dir.length();
    dir.normalize();
    Ray shadowRay(origin, dir);

    float transmittance = 1.0f;
    Hit hit;
    if (parser.getGroup()->intersect(shadowRay, hit, 0)) {
        if (hit.getT() >= maxDist)
            return 1.0f;
        if (hit.getMaterial()->getEmission().length() > 0.0f)
            return 1.0f;
        return 0.0f;
    }
    // while (parser.getGroup()->intersect(shadowRay, hit, 0)) {
    //     float t = hit.getT();
    //     if (t >= maxDist) break;

    //     Material *mat = hit.getMaterial();
    //     if (mat->getEmission().length() > 0.0f) {
    //         return transmittance;
    //     }
    //     if (mat->getType().z() <= 0.0f) {
    //         // 非透明，完全遮挡
    //         return 0.0f;
    //     }
    //     // 透明物体，累乘透明度
    //     transmittance *= mat->getType().z();
    //     // 尝试继续追踪光线
    //     Vector3f nextOrigin = shadowRay.pointAtParameter(t) + dir * EPSILON;
    //     shadowRay = Ray(nextOrigin, dir);
    // }
    return transmittance;
}

Vector3f pathTrace(const Ray &ray, const SceneParser &parser, int depth)
{
    double survival = 1.0;
    
    if (depth > 5) {
        survival = 0.8333;
        if (!russianRoulette(survival))
            return Vector3f::ZERO;
    }
    double rrFactor = 1.0 / survival;

    Hit hit;
    Group *group = parser.getGroup();
    if (!group->intersect(ray, hit, 0))
        return parser.getBackgroundColor();
    
    Material *material = hit.getMaterial();
    Vector3f emission = material->getEmission();

    Vector3f point = ray.pointAtParameter(hit.getT());
    Vector3f normal = hit.getNormal().normalized();
    Vector3f type = material->getType();
    Vector3f direction = ray.getDirection().normalized();
    // Vector3f color = material->getColor();
    Vector3f color = hit.getColor();

    float offset = std::max(EPSILON, hit.getT() * EPSILON);

    double random = getUniform01();
    if (random < type.x()) {
        normal = Vector3f::dot(direction, normal) < 0 ? normal : -normal;
        Vector3f directLighting = Vector3f::ZERO;
        for (int li = 0; li < parser.getNumLights(); ++li) {
            Light *light = parser.getLight(li);
            Vector3f L, lightColor, lightPos;
            light->getIllumination(point + normal * offset, L, lightColor, lightPos);
            float factor = computeTransmittance(point + normal * offset, lightPos, parser);
            if (factor <= 0)
                continue;
            float cosTheta = Vector3f::dot(L.normalized(), normal);
            if (cosTheta > 0) {
                directLighting += lightColor * color * factor * cosTheta / M_PI;
            }
        }
        // cos-weighted 采样
        Vector3f sampleDir = cosineWeightedHemisphereSample(normal);
        // 均匀半球采样
        // Vector3f sampleDir = uniformHemisphereSample(normal);

        Ray diffuseRay(point + normal * offset, sampleDir);

        // 舍弃采样到光源的情况
        if (parser.getGroup()->intersect(diffuseRay, hit, 0)) {
            if (hit.getMaterial()->getEmission().length() > 0.0f) {
                return Vector3f::ZERO;
            }
        }

        Vector3f incomingRadiance = pathTrace(diffuseRay, parser, depth + 1);

        // 均匀半球采样
        // float cosTheta = Vector3f::dot(sampleDir, normal);
        // Vector3f indirectLighting = color * 2 * incomingRadiance * cosTheta;
        // cos-weighted 采样
        Vector3f indirectLighting = color * incomingRadiance;
        return emission + (directLighting + indirectLighting) * rrFactor;
        // return emission + indirectLighting * rrFactor;
    } else if (random < type.x() + type.y()) {
        normal = Vector3f::dot(ray.getDirection(), normal) < 0 ? normal : -normal;
        if (material->isGlossy()) {
            // ======= Glossy 材质逻辑 (Cook-Torrance) ========
            Vector3f wo = -direction.normalized();  // 相机方向
            float roughness = material->getRoughness();
            Vector3f F0 = material->getF0(); // 基础 Fresnel 反射率
            
            // 1. 采样半程向量 h（重要性采样 GGX）
            Vector3f h = importanceSampleGGX(roughness, normal);
            // cos-weighted 采样
            // Vector3f h = cosineWeightedHemisphereSample(normal);
            Vector3f wi = (2 * Vector3f::dot(wo, h) * h - wo).normalized();  // 反射方向

            float NdotL = std::max(0.0f, Vector3f::dot(normal, wi));
            float NdotV = std::max(0.0f, Vector3f::dot(normal, wo));
            float NdotH = std::max(0.0f, Vector3f::dot(normal, h));
            float VdotH = std::max(0.0f, Vector3f::dot(wo, h));

            if (NdotL <= 0 || NdotV <= 0)
                return emission;

            Ray glossyRay(point + normal * offset, wi);
            Vector3f Li = pathTrace(glossyRay, parser, depth + 1);

            // 2. BRDF 计算
            float D = D_GGX(normal, h, roughness);
            Vector3f F = fresnelSchlick(VdotH, F0);
            float G = G_Smith(normal, wo, wi, roughness);

            // 3. pdf 和 BRDF 值
            float pdf = D * NdotH / std::max(4.0f * VdotH, 1e-4f);
            // cos-weighted 采样
            // float pdf = NdotH / M_PI;
            Vector3f specBRDF = D * F * G / std::max(4.0f * NdotL * NdotV, 1e-4f);

            return emission + rrFactor * specBRDF * Li * NdotL / std::max(pdf, 1e-4f);

        } else {
            Ray reflectRay(point + normal * offset, ray.reflectDir(normal));
            return emission + color * rrFactor * pathTrace(reflectRay, parser, depth + 1);
        }

    } else {
        normal = Vector3f::dot(ray.getDirection(), normal) < 0 ? normal : -normal;
        Ray refractRay(point - normal * offset, ray.refractDir(normal, material->getRefractiveIndex()));
        if (refractRay.getDirection().length() < 1e-6) {
            Ray reflectRay(point + normal * offset, ray.reflectDir(normal));
            return emission + color * rrFactor * pathTrace(reflectRay, parser, depth + 1);
        }
        return emission + color * rrFactor * pathTrace(refractRay, parser, depth + 1);
    }
}