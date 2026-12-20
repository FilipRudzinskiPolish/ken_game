#ifndef RAY_COLLISION_H
#define RAY_COLLISION_

#include "raylib.h"
#include "raymath.h"
#include <cmath>
#include <algorithm>

RayCollision GetRayCollisionCylinder(Ray ray, Vector3 position, float radius, float height);

#endif