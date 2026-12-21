#ifndef ENEMY_H
#define ENEMY_H

#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

struct Player;

struct Proj;

enum EnemyType
{
    GOB,
    MUSK,
    HOG,
    MEGA,
    MORTAR,
    EVO_MUSK,
    EVO_MEGA,
    EVO_MORTAR
};

enum EnemyState
{
    IDLE,
    GET_FORWARD,
    ATTACK,
    DEAD,
    START_SLAM,
    SLAM,
    START_JUMP,
    JUMP,
    JUMP_GROUND
};

enum AttackType
{
    ATK_SLAM,
    ATK_JUMP
};

struct Enemy
{
    Vector3 position;
    float height;
    Vector3 velocity;
    float speed;
    bool moving;

    EnemyType type;
    float hitbox_radius;
    Vector3 enemy_forward;

    int hp;
    EnemyState state;
    float attack_cooldown;
    float second_attack_cooldown = 0.0f;
    AttackType attack_type;
    
    float max_distance;
    float min_distance;

    float animation_tick;
    float got_hit;
    float embrittled;
    float cursed;

    float highest = 0.0f;

    bool active;

    void Draw(Texture2D textures[], Camera3D camera, Player player, float dt);

    void Move(float dt, Player player);

    void Action(float dt, Player &player, Proj proj_array[]);

    void Init(EnemyType type);

    void Passive(float dt, Player player);
};

#endif