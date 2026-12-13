#include "headers/load_object.h"
#include "headers/enemy.h"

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