#ifndef PLAYER_H
#define PLAYER_H

#include <raylib.h>
#include <raymath.h>
#include <cmath>
#include <iostream>
#include <algorithm>
#include <random>

enum Card
{
    ICE,
    FIRE,
    DART,
    CURSE,
    BANDIT,
    EWIZ,
    LOG,
    BERSERK
};

struct Enemy;
struct Proj;
struct Lightning;

struct Player
{
    Vector3 position;
    float height;
    Vector3 velocity;
    float speed;
    float min_speed;
    
    Vector2 mouse_pos;
    float sensitivity;
    float hitbox_radius;

    float melee_cooldown;
    float dash_cooldown;

    float bandit_dash_length;
    Vector3 bandit_dash_direct;

    int hp;
    Card deck[8];
    float hand_cooldown[4];
    float hand_attack_cooldown[4];
    int hand_uses[4];
    int equipped_card;

    RenderTexture2D text_texture[4] = {};

    void Move(Camera3D &camera, float dt);

    void Action(Enemy enemy_array[], Camera3D camera, Player player, float dt, Proj proj_array[], Lightning lightning_array[]);
    void ViewAction(Camera3D camera);
    void DrawUI(Texture2D textures[]);

    void Draw(float dt, Texture2D textures[]);

    void Init(std::mt19937 rng);
};

#endif