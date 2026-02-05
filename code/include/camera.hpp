// 独立实现（在 PA1 框架上修改）
#ifndef CAMERA_H
#define CAMERA_H

#include "ray.hpp"
#include "rng.hpp"
#include <vecmath.h>
#include <float.h>
#include <cmath>


class Camera {
public:
    Camera(const Vector3f &center, const Vector3f &direction, const Vector3f &up, int imgW, int imgH) {
        this->center = center;
        this->direction = direction.normalized();
        this->horizontal = Vector3f::cross(this->direction, up).normalized();
        this->up = Vector3f::cross(this->horizontal, this->direction);
        this->width = imgW;
        this->height = imgH;
    }

    // Generate rays for each screen-space coordinate
    virtual Ray generateRay(const Vector2f &point) = 0;
    virtual ~Camera() = default;

    int getWidth() const { return width; }
    int getHeight() const { return height; }

protected:
    // Extrinsic parameters
    Vector3f center;
    Vector3f direction;
    Vector3f up;
    Vector3f horizontal;
    // Intrinsic parameters
    int width;
    int height;
};

// TODO: Implement Perspective camera
// You can add new functions or variables whenever needed.
class PerspectiveCamera : public Camera {

public:
    PerspectiveCamera(const Vector3f &center, const Vector3f &direction,
            const Vector3f &up, int imgW, int imgH, float angle) : Camera(center, direction, up, imgW, imgH) {
        // angle is in radian.
        this->angle = angle;
    }

    Ray generateRay(const Vector2f &point) override {
        // 
        float f = height / (2.0f * tan(angle / 2.0f));
        Vector3f R_c = Vector3f(point.x() - width / 2.0f, - point.y() + height / 2.0f, f);
        Vector3f dir = Matrix3f(horizontal, -up, direction)*R_c;
        return Ray(center, dir.normalized());
    }

private:
    float angle;
};

class DepthCamera : public Camera {
public:
    DepthCamera(const Vector3f &center, const Vector3f &direction,
            const Vector3f &up, int imgW, int imgH, float angle, float focalLength, float aperture) : Camera(center, direction, up, imgW, imgH) {
        this->angle = angle;
        this->focalLength = focalLength;
        this->aperture = aperture;
    }
    Ray generateRay(const Vector2f &point) override {
        // 计算成像平面上的像素点对应的主光线方向（针孔模型）
        float f = height / (2.0f * tan(angle / 2.0f));
        Vector3f sensorPos = Vector3f(point.x() - width / 2.0f, -point.y() + height / 2.0f, f);
        Vector3f rayDir = (Matrix3f(horizontal, -up, direction) * sensorPos).normalized();

        // 沿主光线方向前进 focalLength，得到焦点位置
        Vector3f focusPoint = center + rayDir * focalLength;

        // 在光圈上随机采样一个点（单位圆盘采样，乘以 aperture）
        float r = sqrt(getUniform01()) * aperture * 0.5f;
        float theta = 2 * M_PI * getUniform01();
        Vector3f apertureOffset = r * cos(theta) * horizontal + r * sin(theta) * up;
        Vector3f origin = center + apertureOffset;

        // 方向为焦点位置 - 新原点
        Vector3f newDir = (focusPoint - origin).normalized();

        return Ray(origin, newDir);
    }
private:
    float angle;
    float focalLength;
    float aperture;
};

#endif //CAMERA_H
