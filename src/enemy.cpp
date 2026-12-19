#include "headers/enemy.h"
#include "headers/player.h"
#include "headers/melee_attack.h"
#include "headers/load_object.h"
#include "headers/proj.h"

void Enemy::Draw(Texture2D textures[], Camera3D camera, Player player, float dt)
{
    Color tint = {(unsigned char)255, (unsigned char)255, (unsigned char)255, (unsigned char)255};
    if(embrittled > 0.0f)
    {
        tint.r = (unsigned char)Clamp(tint.r * 0.5f, 0, 255);
        tint.g = (unsigned char)Clamp(tint.g * 0.5f, 0, 255);
    }
    if(cursed > 0.0f)
    {
        tint.r = (unsigned char)Clamp(tint.r * 0.5f, 0, 255);
        tint.b = (unsigned char)Clamp(tint.b * 0.5f, 0, 255);
    }

    if(got_hit > 0.0f)
    {
        tint = {(unsigned char)255, (unsigned char)0, (unsigned char)0, (unsigned char)255};
    }
    if(got_hit > 0.0f)
    {
        got_hit -= 100 * dt;
    }

    if(state == IDLE)
    {
        if(animation_tick > 0.0f)
        {
            animation_tick -= 100 * dt;
        }
        if(animation_tick < 0.0f)
        {
            if(type == MUSK and moving)
            {
                animation_tick = 80.0f;
            }
            else
            {
                animation_tick = 40.0f;
            }
        }
    }

    Camera3D draw_camera = {camera.position, position, camera.up, camera.fovy, camera.projection};
    if(type == GOB)
    {
        Vector2 texture_size = {(float)textures[1].width / 6, (float)textures[1].height};
        float width = height * (texture_size.x / texture_size.y);

        if(state == IDLE)
        {
            if(!moving)
            {
                if(animation_tick > 20.0f)
                {
    
                    DrawBillboardPro(draw_camera, textures[1], {0, 0, texture_size.x, texture_size.y}, position, {0.0f, 1.0f, 0.0f}, {width, height}, {width / 2, 0}, 0.0f, tint);
    
                }
                if(animation_tick <= 20.0f)
                {
    
                    DrawBillboardPro(draw_camera, textures[1], {texture_size.x, 0, texture_size.x, texture_size.y}, position, {0.0f, 1.0f, 0.0f}, {width, height}, {width / 2, 0}, 0.0f, tint);
    
                }
            }
            if(moving)
            {
                if(animation_tick > 20.0f)
                {
    
                    DrawBillboardPro(draw_camera, textures[1], {texture_size.x * 2, 0, texture_size.x, texture_size.y}, position, {0.0f, 1.0f, 0.0f}, {width, height}, {width / 2, 0}, 0.0f, tint);
    
                }
                if(animation_tick <= 20.0f)
                {
    
                    DrawBillboardPro(draw_camera, textures[1], {0, 0, texture_size.x, texture_size.y}, position, {0.0f, 1.0f, 0.0f}, {width, height}, {width / 2, 0}, 0.0f, tint);
    
                }
            }
        }
        if(state == GET_FORWARD)
        {
            DrawBillboardPro(draw_camera, textures[1], {texture_size.x * 3, 0, texture_size.x, texture_size.y}, position, {0.0f, 1.0f, 0.0f}, {width, height}, {width / 2, 0}, 0.0f, tint);
        }
        if(state == ATTACK)
        {
            DrawBillboardPro(draw_camera, textures[1], {texture_size.x * 4, 0, texture_size.x, texture_size.y}, position, {0.0f, 1.0f, 0.0f}, {width, height}, {width / 2, 0}, 0.0f, tint);
        }
        if(state == DEAD)
        {
            DrawBillboardPro(draw_camera, textures[1], {texture_size.x * 5, 0, texture_size.x, texture_size.y}, position, {0.0f, 1.0f, 0.0f}, {width, height}, {width / 2, 0}, 0.0f, tint);
        }
    }

    if(type == MUSK)
    {
        Vector2 texture_size = {(float)textures[4].width / 7, (float)textures[4].height};
        float width = height * (texture_size.x / texture_size.y);

        if(state == IDLE)
        {
            if(!moving)
            {
                if(animation_tick > 20.0f)
                {
    
                    DrawBillboardPro(draw_camera, textures[4], {0, 0, texture_size.x, texture_size.y}, position, {0.0f, 1.0f, 0.0f}, {width, height}, {width / 2, 0}, 0.0f, tint);
    
                }
                if(animation_tick <= 20.0f)
                {
    
                    DrawBillboardPro(draw_camera, textures[4], {texture_size.x, 0, texture_size.x, texture_size.y}, position, {0.0f, 1.0f, 0.0f}, {width, height}, {width / 2, 0}, 0.0f, tint);
    
                }
            }
            if(moving)
            {
                if(animation_tick > 60.0f)
                {
    
                    DrawBillboardPro(draw_camera, textures[4], {texture_size.x * 2, 0, texture_size.x, texture_size.y}, position, {0.0f, 1.0f, 0.0f}, {width, height}, {width / 2, 0}, 0.0f, tint);
    
                }
                else if(animation_tick > 40.0f)
                {
    
                    DrawBillboardPro(draw_camera, textures[4], {0, 0, texture_size.x, texture_size.y}, position, {0.0f, 1.0f, 0.0f}, {width, height}, {width / 2, 0}, 0.0f, tint);
    
                }
                else if(animation_tick > 20.0f)
                {
    
                    DrawBillboardPro(draw_camera, textures[4], {texture_size.x * 3, 0, texture_size.x, texture_size.y}, position, {0.0f, 1.0f, 0.0f}, {width, height}, {width / 2, 0}, 0.0f, tint);
    
                }
                else
                {
    
                    DrawBillboardPro(draw_camera, textures[4], {0, 0, texture_size.x, texture_size.y}, position, {0.0f, 1.0f, 0.0f}, {width, height}, {width / 2, 0}, 0.0f, tint);
    
                }
            }
        }
        if(state == GET_FORWARD)
        {
            DrawBillboardPro(draw_camera, textures[4], {texture_size.x * 4, 0, texture_size.x, texture_size.y}, position, {0.0f, 1.0f, 0.0f}, {width, height}, {width / 2, 0}, 0.0f, tint);
        }
        if(state == ATTACK)
        {
            DrawBillboardPro(draw_camera, textures[4], {texture_size.x * 5, 0, texture_size.x, texture_size.y}, position, {0.0f, 1.0f, 0.0f}, {width, height}, {width / 2, 0}, 0.0f, tint);
        }
        if(state == DEAD)
        {
            DrawBillboardPro(draw_camera, textures[4], {texture_size.x * 6, 0, texture_size.x, texture_size.y}, position, {0.0f, 1.0f, 0.0f}, {width, height}, {width / 2, 0}, 0.0f, tint);
        }
    }

    DrawSphere(position, hitbox_radius, PURPLE);
}

void Enemy::Move(float dt, Player player)
{
    Vector3 difference = Vector3Subtract(player.position, position);
    const float magn = sqrt(pow(difference.x, 2) + pow(difference.z, 2));

    bool too_far = magn > max_distance;
    bool too_close = magn < min_distance;
    int movement_direct = 0;

    if(state == IDLE)
    {
        if(too_close)
        {
            movement_direct = -1;
        }
        if(too_far)
        {
            movement_direct = 1;
        }
        if(too_close or too_far)
        {
            if(moving == false)
            {
                if(type == MUSK)
                {
                    animation_tick = 80.0f;
                }
                else
                {
                    animation_tick = 40.0f;
                }
                moving = true;
            }
            velocity.x += (difference.x / magn) * dt * 20 * movement_direct;
            velocity.z += (difference.z / magn) * dt * 20 * movement_direct;
        }
        else
        {
            if(moving)
            {
                animation_tick = 40.0f;
                moving = false;
            }
        }
    }

    float friction;
    if(state != DEAD)
    {
        friction = 0.6f;
    }
    else
    {
        friction = 0.95f;
    }
    velocity.x *= pow(friction, dt * 60);
    if(position.y > 0.0f or state == DEAD)
    {
        velocity.y -= 100 * dt;
    }
    velocity.z *= pow(friction, dt * 60);

    position.x += velocity.x * speed * dt;
    position.y += velocity.y * dt;
    if(position.y < 0.0f and state != DEAD)
    {
        position.y = 0.0f;
    }
    position.z += velocity.z * speed * dt;
}

void Enemy::Action(float dt, Player &player, Proj proj_array[])
{
    if(attack_cooldown > 0.0f)
    {
        attack_cooldown -= 100 * dt;
    }

    Vector3 difference = Vector3Subtract(player.position, position);
    const float distance = sqrt(pow(difference.x, 2) + pow(difference.z, 2));

    if(type == GOB)
    {
        if(state == IDLE and attack_cooldown <= 0.0f and distance <= max_distance)
        {
            state = GET_FORWARD;
            attack_cooldown = 100.0f;

            enemy_forward = Vector3Subtract(player.position, position);
            enemy_forward.y = 0.0f;
            enemy_forward = Vector3Normalize(enemy_forward);
        }
        if(state == GET_FORWARD and attack_cooldown <= 0.0f)
        {
            state = ATTACK;
            attack_cooldown = 20.0f;

            if(EnemyMeleeAttack(position, enemy_forward, player, 8.0f, 60.0f))
            {
                player.hp -= 10;
            }
        }
        if(state == ATTACK and attack_cooldown <= 0.0f)
        {
            state = IDLE;
            attack_cooldown = 100.0f;
        }

        if(state == GET_FORWARD)
        {
            Vector3 draw_pos = position;
            draw_pos.y = 0.05f;
            DrawAttackArea(draw_pos, enemy_forward, 8.0f, 60.0f, RED);
        }
    }
    else if(type == MUSK)
    {
        if(state == IDLE and attack_cooldown <= 0.0f and distance <= max_distance)
        {
            state = GET_FORWARD;
            attack_cooldown = 100.0f;
        }
        if(state == GET_FORWARD and attack_cooldown <= 0.0f)
        {
            state = ATTACK;
            attack_cooldown = 40.0f;

            enemy_forward = Vector3Subtract(player.position, position);
            enemy_forward.y = 0.0f;
            enemy_forward = Vector3Normalize(enemy_forward);

            Proj* proj = LoadProj(proj_array);
            if(proj)
            {
                Vector3 proj_position = position;
                proj_position.y = 4.0f;
                proj->Init(_MUSK, proj_position, enemy_forward);
            }
        }
        if(state == ATTACK and attack_cooldown <= 0.0f)
        {
            state = IDLE;
            attack_cooldown = 100.0f;
        }
    }
}

void Enemy::Init(EnemyType type)
{
    this->got_hit = 0.0f;
    this->embrittled = 0.0f;
    this->cursed = 0.0f;
    if(type == GOB)
    {
        this->position = {20, 0, 0};
        this->height = 6.0f;
        this->velocity = {0, 0, 0};
        this->speed = 5.0f;
        this->moving = false;

        this->type = type;
        this->hitbox_radius = 1.0f;

        this->hp = 100;
        this->state = IDLE;
        this->attack_cooldown = 0.0f;
        this->max_distance = 8.0f;
        this->min_distance = 6.0f;

        this->animation_tick = 40.0f;
    }
    else if(type == MUSK)
    {
        this->position = {20, 0, 0};
        this->height = 8.0f;
        this->velocity = {0, 0, 0};
        this->speed = 5.0f;
        this->moving = false;

        this->type = type;
        this->hitbox_radius = 2.0f;

        this->hp = 100;
        this->state = IDLE;
        this->attack_cooldown = 0.0f;
        this->max_distance = 20.0f;
        this->min_distance = 16.0f;

        this->animation_tick = 40.0f;
    }
}

void Enemy::Passive(float dt, Player player)
{
    if(embrittled > 0.0f)
    {
        embrittled -= 100 * dt;
    }
    if(embrittled < 0.0f)
    {
        embrittled = 0.0f;
    }

    if(cursed > 0.0f)
    {
        cursed -= 100 * dt;
    }
    if(cursed < 0.0f)
    {
        cursed = 0.0f;
    }

    if(hp <= 0)
    {
        if(state != DEAD)
        {
            Vector3 difference = Vector3Subtract(player.position, position);
            const float magn = sqrt(pow(difference.x, 2) + pow(difference.z, 2));
            velocity.x += (difference.x / magn) * -50;
            velocity.z += (difference.z / magn) * -50;

            velocity.y = 20;
            state = DEAD;
        }
    }
    if(state == DEAD)
    {
        if(position.y <= -5)
        {
            active = false;
        }
    }
}
