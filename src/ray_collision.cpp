#include "headers/ray_collision.h"

RayCollision GetRayCollisionCylinder(Ray ray, Vector3 position, float radius, float height)
{
    RayCollision result = {};
    result.hit = false;

    if (radius <= 0.0f || height <= 0.0f)
        return result;

    Vector3 d = ray.direction;
    Vector3 o = Vector3Subtract(ray.position, position);

    float bestT = INFINITY;

    // Cylinder side intersection
    float a = d.x * d.x + d.z * d.z;
    float b = 2.0f * (o.x * d.x + o.z * d.z);
    float c = o.x * o.x + o.z * o.z - radius * radius;

    if (a > 0.000001f) {
        float discriminant = b * b - 4.0f * a * c;

        if (discriminant >= 0.0f) {
            float sqrtD = sqrtf(discriminant);

            float t1 = (-b - sqrtD) / (2.0f * a);
            float t2 = (-b + sqrtD) / (2.0f * a);

            for (float t : {t1, t2}) {
                if (t < 0.0f || t >= bestT)
                    continue;

                float y = o.y + t * d.y;

                if (y >= 0.0f && y <= height) {
                    bestT = t;
                    result.hit = true;

                    result.point = Vector3Add(
                        ray.position,
                        Vector3Scale(d, t)
                    );

                    result.normal = Vector3Normalize({
                        result.point.x - position.x,
                        0.0f,
                        result.point.z - position.z
                    });
                }
            }
        }
    }

    // Top and bottom cap intersections
    if (fabsf(d.y) > 0.000001f) {
        for (int i = 0; i < 2; i++) {
            float capY = (i == 0) ? 0.0f : height;

            float t = (capY - o.y) / d.y;

            if (t < 0.0f || t >= bestT)
                continue;

            float x = o.x + t * d.x;
            float z = o.z + t * d.z;

            if (x * x + z * z <= radius * radius) {
                bestT = t;
                result.hit = true;

                result.point = Vector3Add(
                    ray.position,
                    Vector3Scale(d, t)
                );

                result.normal = {
                    0.0f,
                    (i == 0) ? -1.0f : 1.0f,
                    0.0f
                };
            }
        }
    }

    if (result.hit) {
        result.distance = bestT * Vector3Length(d);
    }

    return result;
}