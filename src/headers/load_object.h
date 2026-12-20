#ifndef LOAD_OBJECT_H
#define LOAD_OBJECT_H

struct Enemy;
struct Proj;
struct Lightning;

Enemy* LoadEnemy(Enemy enemy_array[]);
Proj* LoadProj(Proj proj_array[]);
Lightning* LoadLightning(Lightning lightning_array[]);

#endif