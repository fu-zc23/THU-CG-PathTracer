#pragma once

#include <vecmath.h>
#include "rng.hpp"

float D_GGX(const Vector3f &n, const Vector3f &h, float roughness);

Vector3f fresnelSchlick(float cosTheta, const Vector3f &F0);

float G_Smith(const Vector3f &n, const Vector3f &v, const Vector3f &l, float roughness);

Vector3f importanceSampleGGX(float roughness, const Vector3f &N);