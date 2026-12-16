#ifndef PROJ_H
#define PROJ_H

#include <raylib.h>
#include <raymath.h>

enum ProjType
{
    BULLET
};

struct Enemy;

struct Player;

struct Proj
{
    Vector3 position;
    Vector3 velocity;
    float speed;

    float hitbox_radius;
    bool friendly;
    ProjType type;

    int dmg;
    bool active;

    void Draw(Camera3D camera, Texture2D textures[]);

    void Move(float dt);

    void Collision(Enemy enemy_array[], Player &player);

    void Init(ProjType type, Vector3 position, Vector3 velocity);
};

#endif