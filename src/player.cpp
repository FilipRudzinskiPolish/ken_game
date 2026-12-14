#include "headers/player.h"
#include "headers/enemy.h"
#include "headers/melee_attack.h"

void Player::Move(Camera3D &camera, float dt)
{
    mouse_pos = Vector2Add({GetMouseDelta().x * sensitivity, GetMouseDelta().y * sensitivity}, mouse_pos);

    if(mouse_pos.y > 1.5f)
    {
        mouse_pos.y = 1.5f;
    }
    if(mouse_pos.y < -1.5f)
    {
        mouse_pos.y = -1.5f;
    }

    Vector2 direction = {0, 0};

    if(IsKeyDown(KEY_A))
    {
        direction.x += sin(mouse_pos.x);
        direction.y -= cos(mouse_pos.x);
    }
    if(IsKeyDown(KEY_D))
    {
        direction.x -= sin(mouse_pos.x);
        direction.y += cos(mouse_pos.x);
    }
    if(IsKeyDown(KEY_W))
    {
        direction.x += cos(mouse_pos.x);
        direction.y += sin(mouse_pos.x);
    }
    if(IsKeyDown(KEY_S))
    {
        direction.x -= cos(mouse_pos.x);
        direction.y -= sin(mouse_pos.x);
    }

    float magn = sqrt(pow(direction.x, 2) + pow(direction.y, 2));
    if(magn != 0)
    {
        velocity.x += (direction.x / magn) * dt * 20;
        velocity.z += (direction.y / magn) * dt * 20;
    }

    const float friction = 0.6f;
    velocity.x *= pow(friction, dt * 60);
    velocity.z *= pow(friction, dt * 60);

    position.x += velocity.x * speed * dt;
    position.z += velocity.z * speed * dt;

    camera.position = position;

    camera.target = {
        position.x + cos(mouse_pos.y) * cos(mouse_pos.x),
        position.y - sin(mouse_pos.y),
        position.z + cos(mouse_pos.y) * sin(mouse_pos.x)
    };

    if(speed > min_speed)
    {
        speed -= 1000 * dt;
    }
    if(speed < min_speed)
    {
        speed = min_speed;
    }
}

void Player::Action(Enemy enemy_array[], Camera3D camera, Player player, float dt)
{
    if(melee_cooldown > 0.0f)
    {
        melee_cooldown -= 100 * dt;
    }
    if(melee_cooldown < 0.0f)
    {
        melee_cooldown = 0;
    }
    if(dash_cooldown > 0.0f)
    {
        dash_cooldown -= 100 * dt;
    }

    Vector3 player_forward = Vector3Subtract(camera.target, camera.position);
    player_forward.y = 0.0f;
    player_forward = Vector3Normalize(player_forward);

    if(IsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
        if(melee_cooldown <= 0.0f)
        {
            melee_cooldown = 50.0f;
            for(int i = 0; i < 256; i++)
            {
                if(enemy_array[i].active)
                {
                    if(PlayerMeleeAttack(enemy_array[i], player_forward, player, 8.0f, 60.0f))
                    {
                        enemy_array[i].hp -= 30;
                    }
                }
            }
        }
    }

    if(IsKeyPressed(KEY_LEFT_SHIFT))
    {
        if(dash_cooldown <= 100.0f)
        {
            dash_cooldown += 100.0f;
            speed = 300.0f;
        }
    }
}

void Player::ViewAction(Camera3D camera)
{
    Vector3 player_forward = Vector3Subtract(camera.target, camera.position);
    player_forward.y = 0.0f;
    player_forward = Vector3Normalize(player_forward);

    Vector3 draw_pos = position;
    draw_pos.y = 0.05f;
    DrawAttackArea(draw_pos, player_forward, 8.0f, 60.0f, RED);

    draw_pos = position;
    draw_pos.y = 0.0f;
    DrawSphere(draw_pos, hitbox_radius, PURPLE);
}

void Player::Draw(float dt, Texture2D textures[])
{
    Vector2 texture_size = {(float)textures[2].width / 4, (float)textures[2].height};
    const int scale = 3;
    Vector2 draw_pos = {2560 - texture_size.x * scale + 100, 1440 - texture_size.y * scale + 100};

    const float COOLDOWN = 50.0f;
    if(melee_cooldown < COOLDOWN - 20)
    {
        DrawTexturePro(textures[2], {0, 0, texture_size.x, texture_size.y}, {draw_pos.x, draw_pos.y + (((texture_size.y * scale) / (COOLDOWN - 20)) * melee_cooldown), texture_size.x * scale, texture_size.y * scale}, {0, 0}, 0.0f, WHITE);
    }
    else if(melee_cooldown > COOLDOWN - 5)
    {
        DrawTexturePro(textures[2], {texture_size.x, 0, texture_size.x, texture_size.y}, {draw_pos.x, draw_pos.y, texture_size.x * scale, texture_size.y * scale}, {0, 0}, 0.0f, WHITE);
    }
    else if(melee_cooldown > COOLDOWN - 10)
    {
        DrawTexturePro(textures[2], {texture_size.x * 2, 0, texture_size.x, texture_size.y}, {draw_pos.x, draw_pos.y, texture_size.x * scale, texture_size.y * scale}, {0, 0}, 0.0f, WHITE);
    }
    else if(melee_cooldown > COOLDOWN - 15)
    {
        DrawTexturePro(textures[2], {texture_size.x * 3, 0, texture_size.x, texture_size.y}, {draw_pos.x, draw_pos.y, texture_size.x * scale, texture_size.y * scale}, {0, 0}, 0.0f, WHITE);
    }

    DrawText(TextFormat("%d", hp), 50, 100, 100, BLACK);
    DrawText(TextFormat("%f", std::round(dash_cooldown)), 50, 200, 100, BLACK);
    DrawText(TextFormat("%f", std::round(speed)), 50, 300, 100, BLACK);
}

void Player::Init()
{
    this->position = {0, 5, 0};
    this->velocity = {0, 0, 0};
    this->speed = 60.0f;
    this->min_speed = speed;

    this->mouse_pos = {0, 0};
    this->sensitivity = 0.003f;
    this->hitbox_radius = 1.0f;

    this->melee_cooldown = 0.0f;
    this->dash_cooldown = 0.0f;

    this->hp = 100;
}
