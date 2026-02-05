// 独立实现
#include "ray_tracer.hpp"

const float EPSILON = 1e-3f;

float shadowFactor(const Vector3f &origin, const Vector3f &target, const Vector3f &normal, const SceneParser &parser)
{
    Vector3f dir = target - origin;
    float maxDist = dir.length();
    dir.normalize();
    Ray shadowRay(origin + dir * EPSILON, dir);
    float transmittance = 1.0f;
    Hit hit;

    while (parser.getGroup()->intersect(shadowRay, hit, 0.0f)) {
        float t = hit.getT();
        if (t > maxDist)
            break;
        Material *m = hit.getMaterial();
        if (m->getEmission().length() > 0)
            break;
        if (m->getType().z() <= 0)
            return 0.0f;
        Vector3f nextOrigin = shadowRay.pointAtParameter(hit.getT()) + EPSILON * dir;
        shadowRay = Ray(nextOrigin, dir);
        transmittance *= m->getRefractIntensity();
    }

    // if (parser.getGroup()->intersect(shadowRay, hit, 0)) {
    //     if (hit.getT() >= maxDist)
    //         return 1.0f;
    //     if (hit.getMaterial()->getEmission().length() > 0.0f)
    //         return 1.0f;
    //     return 0.0f;
    // }

    return transmittance;
}

Vector3f traceRay(const Ray &ray, SceneParser &parser, int depth, float weight)
{
    if (depth == 0 || weight < 1e-4)
        return Vector3f::ZERO;
    Hit hit;
    Group* group = parser.getGroup();
    bool isIntersect = group->intersect(ray, hit, 0);
    if (isIntersect) {
        Vector3f finalColor = Vector3f::ZERO;
        Material* material = hit.getMaterial();
        Vector3f point = ray.pointAtParameter(hit.getT());
        Vector3f normal = hit.getNormal().normalized();
        normal = Vector3f::dot(ray.getDirection(), normal) < 0 ? normal : -normal;

        // 计算直接光照
        for (int li = 0; li < parser.getNumLights(); ++li) {
            Light* light = parser.getLight(li);
            Vector3f L, lightColor, lightPos;
            light->getIllumination(point, L, lightColor, lightPos);
            float factor = shadowFactor(point, lightPos, normal, parser);
            // finalColor += material->Shade(ray, normal, L, lightColor) * factor;
            finalColor += material->Shade(ray, normal, L, lightColor) * factor * material->getType().x();
        }

        float offset = std::max(EPSILON, hit.getT() * EPSILON);

        // 计算镜面反射
        if (material->getType().y() > 0) {
            Ray reflectRay(point + offset * normal, ray.reflectDir(normal));
            // float reflectWeight = weight * material->getReflectIntensity();
            float reflectWeight = weight * material->getType().y();
            finalColor += reflectWeight * traceRay(reflectRay, parser, depth - 1, reflectWeight);
        }

        // 计算折射
        if (material->getType().z() > 0) {
            Ray refractRay(point - offset * normal, ray.refractDir(normal, material->getRefractiveIndex()));
            // float refractWeight = weight * material->getRefractIntensity();
            float refractWeight = weight * material->getType().z();
            finalColor += refractWeight * traceRay(refractRay, parser, depth - 1, refractWeight);
        }
        return finalColor;
    } else {
        return parser.getBackgroundColor();
    }
}
