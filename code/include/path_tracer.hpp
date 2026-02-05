#ifndef PATH_TRACER_H
#define PATH_TRACER_H

#include <vecmath.h>
#include <random>
#include "scene_parser.hpp"
#include "ray.hpp"
#include "hit.hpp"
#include "group.hpp"
#include "light.hpp"
#include "rng.hpp"
#include "Cook-Torrance.hpp"

Vector3f pathTrace(const Ray &ray, const SceneParser &parser, int depth);

#endif