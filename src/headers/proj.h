#ifndef PROJ_H
#define PROJ_H

#include <raylib.h>
#include <raymath.h>

enum ProjType
{
    _MUSK,
    _ICE,
    _FIRE,
    _DART,
    _CURSE,
    _LOG,
    _MEGA,
    _MEGA_SLOW,
    _MEGA_FAST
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
    int pierce;
    bool hit_enemies[256];
    bool active;

    float animation_frame;
    float life;

    void Draw(Camera3D camera, Texture2D textures[], float dt);

    void Move(float dt);

    void Collision(Enemy enemy_array[], Player &player);

    void Init(ProjType type, Vector3 position, Vector3 velocity);
};

#endif