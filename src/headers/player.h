#ifndef PLAYER_H
#define PLAYER_H

#include <raylib.h>
#include <raymath.h>
#include <cmath>
#include <iostream>

enum Card
{
    ICE,
    FIRE,
    DART,
    CURSE,
    BARB
};

struct Enemy;

struct Player
{
    Vector3 position;
    Vector3 velocity;
    float speed;
    float min_speed;
    
    Vector2 mouse_pos;
    float sensitivity;
    float hitbox_radius;

    float melee_cooldown;
    float dash_cooldown;

    int hp;
    Card deck[8];
    float hand_cooldown[4];
    float hand_attack_cooldown[4];
    int hand_uses[4];
    int equipped_card;

    void Move(Camera3D &camera, float dt);

    void Action(Enemy enemy_array[], Camera3D camera, Player player, float dt);
    void ViewAction(Camera3D camera);

    void Draw(float dt, Texture2D textures[]);

    void Init();
};

#endif