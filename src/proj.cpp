#include "headers/proj.h"
#include "headers/enemy.h"
#include "headers/player.h"

void Proj::Draw(Camera3D camera, Texture2D textures[], float dt)
{
    //DrawSphere(position, hitbox_radius, GRAY);
    Camera3D draw_camera = {camera.position, position, camera.up, camera.fovy, camera.projection};
    Vector2 texture_size = {(float)textures[6].width / 8, (float)textures[6].height};

    if(type == _MUSK)
    {
        float height = 2.5f;
        float width = height * (texture_size.x / texture_size.y);
        DrawBillboardPro(draw_camera, textures[6], {texture_size.x * 6, 0, texture_size.x, texture_size.y}, position, {0.0f, 1.0f, 0.0f}, {width, height}, {width / 2, height / 2}, 0.0f, WHITE);
    }
    else if(type == _FIRE)
    {
        float height = 2.5f;
        float width = height * (texture_size.x / texture_size.y);
        DrawBillboardPro(draw_camera, textures[6], {0, 0, texture_size.x, texture_size.y}, position, {0.0f, 1.0f, 0.0f}, {width, height}, {width / 2, height / 2}, 0.0f, WHITE);
    }
    else if(type == _ICE)
    {
        float height = 2.5f;
        float width = height * (texture_size.x / texture_size.y);
        DrawBillboardPro(draw_camera, textures[6], {texture_size.x, 0, texture_size.x, texture_size.y}, position, {0.0f, 1.0f, 0.0f}, {width, height}, {width / 2, height / 2}, 0.0f, WHITE);
    }
    else if(type == _DART)
    {
        float height = 2.5f;
        float width = height * (texture_size.x / texture_size.y);
        DrawBillboardPro(draw_camera, textures[6], {texture_size.x * 2, 0, texture_size.x, texture_size.y}, position, {0.0f, 1.0f, 0.0f}, {width, height}, {width / 2, height / 2}, 0.0f, WHITE);
    }
    else if(type == _CURSE)
    {
        float height = 2.5f;
        float width = height * (texture_size.x / texture_size.y);
        DrawBillboardPro(draw_camera, textures[6], {texture_size.x * 3, 0, texture_size.x, texture_size.y}, position, {0.0f, 1.0f, 0.0f}, {width, height}, {width / 2, height / 2}, 0.0f, WHITE);
    }
    else if(type == _LOG)
    {
        if(animation_frame <= 0.0f)
        {
            animation_frame = 40.0f;
        }
        animation_frame -= 100 * dt;

        float height = 4.5f;
        float width = height * (texture_size.x / texture_size.y);
        if(animation_frame > 20.0f)
        {
            DrawBillboardPro(draw_camera, textures[6], {texture_size.x * 4, 0, texture_size.x, texture_size.y}, position, {0.0f, 1.0f, 0.0f}, {width, height}, {width / 2, height / 2}, 0.0f, WHITE);
        }
        else if(animation_frame <= 20.0f)
        {
            DrawBillboardPro(draw_camera, textures[6], {texture_size.x * 5, 0, texture_size.x, texture_size.y}, position, {0.0f, 1.0f, 0.0f}, {width, height}, {width / 2, height / 2}, 0.0f, WHITE);
        }
    }
    else if(type == _MEGA or type == _MEGA_SLOW or type == _MEGA_FAST)
    {
        float height = 5.0f;
        float width = height * (texture_size.x / texture_size.y);
        DrawBillboardPro(draw_camera, textures[6], {texture_size.x * 7, 0, texture_size.x, texture_size.y}, position, {0.0f, 1.0f, 0.0f}, {width, height}, {width / 2, height / 2}, 0.0f, WHITE);
    }
}

void Proj::Move(float dt)
{
    life -= 100 * dt;
    if(life <= 0.0f)
    {
        active = false;
    }

    position.x += velocity.x * speed * dt;
    position.y += velocity.y * speed * dt;
    if(type ==_LOG)
    {
        const float bottom = 1.0f;
        if(position.y > bottom)
        {
            velocity.y -= 1 * dt;
        }
        if(position.y < bottom)
        {
            position.y = bottom;
        }
    }
    if(type ==_CURSE)
    {
        velocity.y -= 0.5f * dt;
    }
    position.z += velocity.z * speed * dt;

    bool outside_x = position.x >= 100.0f or position.x <= -100.0f;
    bool outside_z = position.z >= 100.0f or position.z <= -100.0f;
    bool outside_y = position.y >= 50.0f or position.y <= -1.0f;
    if(outside_x or outside_z or outside_y)
    {
        active = false;
    }
}

void Proj::Collision(Enemy enemy_array[], Player &player)
{
    if(friendly)
    {
        for(int i = 0; i< 256; i++)
        {
            if(enemy_array[i].active)
            {
                if((hit_enemies[i] == false and type == _LOG) or type != _LOG)
                {
                    Vector3 direction = Vector3Subtract(enemy_array[i].position, position);
                    direction.y = 0.0f;
                    float distance = Vector3Length(direction);

                    if(distance <= hitbox_radius + enemy_array[i].hitbox_radius)
                    {
                        bool bottom_check = position.y + hitbox_radius > enemy_array[i].position.y;
                        bool top_check = position.y - hitbox_radius < enemy_array[i].position.y + enemy_array[i].height;
                        if((bottom_check and top_check) or (position.y <= enemy_array[i].position.y + enemy_array[i].height and position.y >= enemy_array[i].position.y))
                        {
                            if(type != _FIRE)
                            {
                                enemy_array[i].got_hit = 20.0f;
                                float dmg_mult = 1.0f;
                                if(enemy_array[i].embrittled > 0.0f)
                                {
                                    dmg_mult += 0.5f;
                                }
                                enemy_array[i].hp -= dmg * dmg_mult;
                                if(type == _ICE)
                                {
                                    enemy_array[i].embrittled = 300.0f;
                                }
                                if(type == _CURSE)
                                {
                                    enemy_array[i].cursed = 400.0f;
                                }
                            }
                            else
                            {
                                for(int i = 0; i < 256; i++)
                                {
                                    if(enemy_array[i].active)
                                    {
                                        Vector3 direction = Vector3Subtract(enemy_array[i].position, position);
                                        direction.y = 0.0f;
                                        float distance = Vector3Length(direction);
                                        if(distance <= 12.0f + enemy_array[i].hitbox_radius)
                                        {
                                            enemy_array[i].got_hit = 20.0f;
                                            enemy_array[i].hp -= dmg;
                                        }
                                    }   
                                }
                            }

                            pierce -= 1;
                            if(pierce <= 0)
                            {
                                active = false;
                                break;
                            }
                            else
                            {
                                hit_enemies[i] = true;
                            }
                        }
                    }
                }
            }
        }
    }
    else if(!friendly)
    {
        Vector3 direction = Vector3Subtract(player.position, position);
        direction.y = 0.0f;
        float distance = Vector3Length(direction);

        if(distance <= hitbox_radius + player.hitbox_radius)
        {
            bool bottom_check = position.y + hitbox_radius > player.position.y - player.height;
            bool top_check = position.y - hitbox_radius < player.position.y;
            if((bottom_check and top_check) or (position.y <= player.position.y and position.y >= player.position.y - player.height))
            {
                player.hp -= dmg;
                active = false;
            }
        }
    }
}

void Proj::Init(ProjType type, Vector3 position, Vector3 velocity)
{
    this->animation_frame = 40;
    this->life = 1000;
    if(type == _MUSK)
    {
        this->position = position;
        this->velocity = velocity;
        this->speed = 50.0f;

        this->hitbox_radius = 1.0f;
        this->friendly = false;
        this->type = type;

        this->dmg = 10;
    }
    if(type == _ICE)
    {
        this->position = position;
        this->velocity = velocity;
        this->speed = 50.0f;

        this->hitbox_radius = 1.0f;
        this->friendly = true;
        this->type = type;

        this->dmg = 10;
        this->pierce = 1;
    }
    if(type == _FIRE)
    {
        this->position = position;
        this->velocity = velocity;
        this->speed = 50.0f;

        this->hitbox_radius = 1.0f;
        this->friendly = true;
        this->type = type;

        this->dmg = 10;
        this->pierce = 1;
    }
    if(type == _DART)
    {
        this->position = position;
        this->velocity = velocity;
        this->speed = 100.0f;

        this->hitbox_radius = 1.0f;
        this->friendly = true;
        this->type = type;

        this->dmg = 10;
        this->pierce = 1;
    }
    if(type == _CURSE)
    {
        this->position = position;
        this->velocity = velocity;
        this->speed = 50.0f;

        this->hitbox_radius = 1.0f;
        this->friendly = true;
        this->type = type;

        this->dmg = 10;
        this->pierce = 1;
    }
    if(type == _LOG)
    {
        this->position = position;
        this->velocity = velocity;
        this->speed = 50.0f;

        this->hitbox_radius = 3.0f;
        this->friendly = true;
        this->type = type;

        this->dmg = 10;
        this->pierce = 10;
        for(int i = 0; i < 256; i++)
        {
            hit_enemies[i] = false;
        }
    }
    if(type == _MEGA)
    {
        this->position = position;
        this->velocity = velocity;
        this->speed = 40.0f;

        this->hitbox_radius = 3.0f;
        this->friendly = false;
        this->type = type;

        this->dmg = 10;
    }
    if(type == _MEGA_SLOW)
    {
        this->position = position;
        this->velocity = velocity;
        this->speed = 20.0f;

        this->hitbox_radius = 3.0f;
        this->friendly = false;
        this->type = type;

        this->dmg = 10;
    }
    if(type == _MEGA_FAST)
    {
        this->position = position;
        this->velocity = velocity;
        this->speed = 60.0f;

        this->hitbox_radius = 3.0f;
        this->friendly = false;
        this->type = type;

        this->dmg = 10;
    }
}