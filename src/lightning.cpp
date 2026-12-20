#include "headers/lightning.h"

void Lightning::Init(Vector3 start, Vector3 end)
{
    this->lifetime = 20;

    const float spread = 0.4f;
    for(int i = 0; i < SEGMENTS; i++)
    {
        float t = (float)i / SEGMENTS;

        Vector3 point = Vector3Lerp(start, end, t);

        if(i != 0 && i != SEGMENTS)
        {
            point.x += GetRandomValue(-100, 100) / 100.0f * spread;
            point.y += GetRandomValue(-100, 100) / 100.0f * spread;
            point.z += GetRandomValue(-100, 100) / 100.0f * spread;
        }

        this->points[i] = point;
    }

    for(int i = 0; i < 4; i++)
    {
        Vector3 branch_start = points[i * 2 + 2];
        Vector3 branch_end = {
            branch_start.x + GetRandomValue(-100, 100) / 100.0f * spread,
            branch_start.y + GetRandomValue(-100, 100) / 100.0f * spread,
            branch_start.z + GetRandomValue(-100, 100) / 100.0f * spread
        };
        for(int j = 0; j < 4; j++)
        {
            float t = (float)j / 4;
            Vector3 point = Vector3Lerp(branch_start, branch_end, t);

            if(j != 0 && j != 3)
            {
                point.x += GetRandomValue(-100, 100) / 100.0f * spread;
                point.y += GetRandomValue(-100, 100) / 100.0f * spread;
                point.z += GetRandomValue(-100, 100) / 100.0f * spread;
            }

            this->branches[j + (4 * i)] = point;
        }
    }
}

void Lightning::Passive(float dt)
{
    if(lifetime > 0.0f)
    {
        lifetime -= 100 * dt;
    }
    if(lifetime <= 0.0f)
    {
        active = false;
    }
}

void Lightning::Draw()
{
    for(int i = 0; i < SEGMENTS - 1; i++)
    {
        //DrawLine3D(points[i], points[i + 1], YELLOW);

        DrawCylinderEx(points[i], points[i + 1], 0.025f, 0.025f, 6, WHITE);
        rlDisableDepthMask();
        DrawCylinderEx(points[i], points[i + 1], 0.08f, 0.08f, 6, Fade(YELLOW, 0.5f));
        rlEnableDepthMask();
    }
    
    for(int i = 0; i < 4; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            DrawCylinderEx(branches[j + (4 * i)], branches[j + (4 * i) + 1], 0.02f, 0.02f, 6, YELLOW);
            DrawCylinderEx(branches[j + (4 * i)], branches[j + (4 * i) + 1], 0.01f, 0.01f, 6, WHITE);
        }
    }
}
