#ifndef PLAYER_H
#define PLAYER_H

#include <raylib.h>
#include <raymath.h>
#include <cmath>
#include <iostream>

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

    void Move(Camera3D &camera, float dt);

    void Action(Enemy enemy_array[], Camera3D camera, Player player, float dt);
    void ViewAction(Camera3D camera);

    void Draw(float dt, Texture2D textures[]);

    void Init();
};

#endif