#ifndef ENEMY_H
#define ENEMY_H

#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

struct Player;

enum EnemyType
{
    MELEE
};

enum EnemyState
{
    IDLE,
    GET_FORWARD,
    ATTACK,
    DEAD
};

struct Enemy
{
    Vector3 position;
    Vector3 velocity;
    float speed;
    bool moving;

    EnemyType type;
    float hitbox_radius;
    Vector3 enemy_forward;

    int hp;
    EnemyState state;
    float attack_cooldown;
    float max_distance;
    float min_distance;

    float animation_tick;

    bool active;

    void Draw(Texture2D textures[], Camera3D camera, Player player, float dt);

    void Move(float dt, Player player);

    void Action(float dt, Player &player);

    void Init(EnemyType type);

    void Passive(float dt, Player player);
};

#endif