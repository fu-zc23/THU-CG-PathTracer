#ifndef RAY_TRACER_H
#define RAY_TRACER_H

#include <vecmath.h>
#include "scene_parser.hpp"
#include "ray.hpp"
#include "hit.hpp"
#include "group.hpp"
#include "light.hpp"

Vector3f traceRay(const Ray &ray, SceneParser &parser, int depth, float weight);

#endif