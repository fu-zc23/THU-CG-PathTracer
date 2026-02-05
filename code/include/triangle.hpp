// get_hit_color 函数参考了 https://github.com/zhanglbthu/THU2023Spring-CG-FinalProject/blob/main/code/include/triangle.hpp
#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "object3d.hpp"
#include <vecmath.h>
#include <cmath>
#include <iostream>
using namespace std;

// TODO: implement this class and add more fields as necessary,
class Triangle: public Object3D {

public:
	Triangle() = delete;

    // a b c are three vertex positions of the triangle
	Triangle( const Vector3f& a, const Vector3f& b, const Vector3f& c, Material* m) : Object3D(m) {
		vertices[0] = a;
		vertices[1] = b;
		vertices[2] = c;
		normal = Vector3f::cross(vertices[1] - vertices[0], vertices[2] - vertices[0]).normalized();
		at = Vector2f::ZERO;
		bt = Vector2f::ZERO;
		ct = Vector2f::ZERO;
		an = Vector3f::ZERO;
		bn = Vector3f::ZERO;
		cn = Vector3f::ZERO;
	}

	bool intersect( const Ray& ray,  Hit& hit , float tmin) override {
		float t, beta, gamma;
		Vector3f E_1 = vertices[0] - vertices[1];
		Vector3f E_2 = vertices[0] - vertices[2];
		Vector3f S = vertices[0] - ray.getOrigin();
		float denom = Matrix3f(ray.getDirection(), E_1, E_2).determinant();
		if (denom) {
			t = Matrix3f(S, E_1, E_2).determinant() / denom;
			beta = Matrix3f(ray.getDirection(), S, E_2).determinant() / denom;
			gamma = Matrix3f(ray.getDirection(), E_1, S).determinant() / denom;
			if (t > tmin && t < hit.getT() && beta >= 0.0f && gamma >= 0.0f && (beta + gamma) <= 1.0f) {
				hit.set(t, material, get_normal(ray.pointAtParameter(t)));
				// hit.set(t, material, normal);
				set_hit_color(hit, ray.pointAtParameter(t));
				return true;
			}
		}
        return false;
	}

	void set_vt(Vector2f a, Vector2f b, Vector2f c) {
		at = a;
		bt = b;
		ct = c;
	}

	void set_vn(Vector3f a, Vector3f b, Vector3f c) {
		an = a;
		bn = b;
		cn = c;
	}

	Vector3f get_normal(const Vector3f& position) {
		// 法向插值
		if (an == Vector3f::ZERO || bn == Vector3f::ZERO || cn == Vector3f::ZERO)
			return normal;
		Vector3f va = vertices[0] - position;
		Vector3f vb = vertices[1] - position;
		Vector3f vc = vertices[2] - position;
		float ra = Vector3f::cross(vb, vc).length();
		float rb = Vector3f::cross(vc, va).length();
		float rc = Vector3f::cross(va, vb).length();
		return (an * ra + bn * rb + cn * rc).normalized();
	}

	void set_hit_color(Hit& h, const Vector3f& position) override {
		if (material->getTexture()) {
			Vector3f va = vertices[0] - position;
			Vector3f vb = vertices[1] - position;
			Vector3f vc = vertices[2] - position;
			// 重心权重
			float ra = Vector3f::cross(vb, vc).length();
			float rb = Vector3f::cross(vc, va).length();
			float rc = Vector3f::cross(va, vb).length();
			Vector2f uv = (at * ra + bt * rb + ct * rc) / (ra + rb + rc);
			h.setColor(material->getTextureColor(uv));
		} else {
			h.setColor(material->getColor());
		}
	}

	Vector3f normal;
	Vector3f vertices[3];
protected:
	Vector2f at, bt, ct;
	Vector3f an, bn, cn;
};

#endif //TRIANGLE_H
