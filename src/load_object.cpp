#include "headers/load_object.h"
#include "headers/enemy.h"
#include "headers/proj.h"
#include "headers/lightning.h"

Enemy *LoadEnemy(Enemy enemy_array[])
{
    for(int i = 0; i < 256; i++)
    {
        if(!enemy_array[i].active)
        {
            enemy_array[i].active = true;
            return &enemy_array[i];
        }
    }

    return nullptr;
}

Proj *LoadProj(Proj proj_array[])
{
    for(int i = 0; i < 256; i++)
    {
        if(!proj_array[i].active)
        {
            proj_array[i].active = true;
            return &proj_array[i];
        }
    }

    return nullptr;
}

Lightning *LoadLightning(Lightning lightning_array[])
{
    for(int i = 0; i < 10; i++)
    {
        if(!lightning_array[i].active)
        {
            lightning_array[i].active = true;
            return &lightning_array[i];
        }
    }

    return nullptr;
}
