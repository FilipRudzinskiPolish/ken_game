#ifndef LIGHTNING_H
#define LIGHTNING_H

#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

#define SEGMENTS 15

struct Lightning
{
    Vector3 points[15];
    Vector3 branches[16];
    float lifetime;
    bool active;
    
    void Init(Vector3 start, Vector3 end);
    void Passive(float dt);
    void Draw();
};

#endif