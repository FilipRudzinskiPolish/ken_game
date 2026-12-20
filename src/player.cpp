#include "headers/player.h"
#include "headers/enemy.h"
#include "headers/melee_attack.h"
#include "headers/proj.h"
#include "headers/load_object.h"
#include "headers/text_outline.h"
#include "headers/ray_collision.h"
#include "headers/lightning.h"

#define ICE_USES 3
#define FIRE_USES 3
#define DART_USES 3
#define CURSE_USES 3
#define BANDIT_USES 3
#define EWIZ_USES 3
#define LOG_USES 3
#define BERSERK_USES 3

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
    float velocity_speed_thing;
    if(bandit_dash_length <= 0.0f)
    {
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

        velocity_speed_thing = 20;
    }
    else if (bandit_dash_length > 0.0f)
    {
        Vector3 forward = Vector3Subtract(camera.target, camera.position);
        forward.y = 0.0f;
        forward = Vector3Normalize(forward);

        bandit_dash_direct = Vector3Normalize(Vector3Lerp(bandit_dash_direct, forward, 0.05f));

        direction.x = bandit_dash_direct.x;
        direction.y = bandit_dash_direct.z;

        velocity_speed_thing = 50;
    }

    float magn = sqrt(pow(direction.x, 2) + pow(direction.y, 2));
    if(magn != 0)
    {
        velocity.x += (direction.x / magn) * dt * velocity_speed_thing;
        velocity.z += (direction.y / magn) * dt * velocity_speed_thing;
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

void Player::Action(Enemy enemy_array[], Camera3D camera, Player player, float dt, Proj proj_array[], Lightning lightning_array[])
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
    if(bandit_dash_length > 0.0f)
    {
        bandit_dash_length -= 100 * dt;
    }
    for(int i = 0; i < 4; i++)
    {
        if(hand_attack_cooldown[i] > 0.0f)
        {
            hand_attack_cooldown[i] -= 100 * dt;
        }
    }
    for(int i = 0; i < 4; i++)
    {
        if(hand_cooldown[i] > 0.0f)
        {
            hand_cooldown[i] -= 100 * dt;
        }
    }

    Vector3 player_forward = Vector3Subtract(camera.target, camera.position);
    player_forward.y = 0.0f;
    player_forward = Vector3Normalize(player_forward);

    if(IsKeyPressed(KEY_F))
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
                        enemy_array[i].got_hit = 20.0f;
                        enemy_array[i].hp -= 30;
                    }
                }
            }
        }
    }

    if(IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
    {
        if(deck[equipped_card - 1] == BANDIT)
        {
            if(hand_attack_cooldown[equipped_card - 1] <= 0.0f and hand_cooldown[equipped_card - 1] <= 0.0f)
            {
                hand_attack_cooldown[equipped_card - 1] = 20.0f;
                for(int i = 0; i < 256; i++)
                {
                    if(enemy_array[i].active)
                    {
                        if(PlayerMeleeAttack(enemy_array[i], player_forward, player, 8.0f, 60.0f))
                        {
                            enemy_array[i].got_hit = 20.0f;
                            enemy_array[i].hp -= 30;
                            bandit_dash_length = 0.0f;
                        }
                    }
                }
            }
        }
    }

    if(IsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
        if(deck[equipped_card - 1] == ICE)
        {
            if(hand_attack_cooldown[equipped_card - 1] <= 0.0f and hand_cooldown[equipped_card - 1] <= 0.0f)
            {
                hand_uses[equipped_card - 1] -= 1;
                hand_attack_cooldown[equipped_card - 1] = 20.0f;
                Proj* proj = LoadProj(proj_array);
                if(proj)
                {
                    Vector3 forward = Vector3Subtract(camera.target, camera.position);
                    forward = Vector3Normalize(forward);
                    proj->Init(_ICE, position, forward);
                }
            }
        }
        //################################
        if(deck[equipped_card - 1] == FIRE)
        {
            if(hand_attack_cooldown[equipped_card - 1] <= 0.0f and hand_cooldown[equipped_card - 1] <= 0.0f)
            {
                hand_uses[equipped_card - 1] -= 1;
                hand_attack_cooldown[equipped_card - 1] = 20.0f;
                Proj* proj = LoadProj(proj_array);
                if(proj)
                {
                    Vector3 forward = Vector3Subtract(camera.target, camera.position);
                    forward = Vector3Normalize(forward);
                    proj->Init(_FIRE, position, forward);
                }
            }
        }
        //################################
        if(deck[equipped_card - 1] == DART)
        {
            if(hand_attack_cooldown[equipped_card - 1] <= 0.0f and hand_cooldown[equipped_card - 1] <= 0.0f)
            {
                hand_uses[equipped_card - 1] -= 1;
                hand_attack_cooldown[equipped_card - 1] = 20.0f;
                Proj* proj = LoadProj(proj_array);
                if(proj)
                {
                    Vector3 forward = Vector3Subtract(camera.target, camera.position);
                    forward = Vector3Normalize(forward);
                    proj->Init(_DART, position, forward);
                }
            }
        }
        //################################
        if(deck[equipped_card - 1] == CURSE)
        {
            if(hand_attack_cooldown[equipped_card - 1] <= 0.0f and hand_cooldown[equipped_card - 1] <= 0.0f)
            {
                hand_uses[equipped_card - 1] -= 1;
                hand_attack_cooldown[equipped_card - 1] = 20.0f;
                Proj* proj = LoadProj(proj_array);
                if(proj)
                {
                    Vector3 forward = Vector3Subtract(camera.target, camera.position);
                    forward = Vector3Normalize(forward);
                    proj->Init(_CURSE, position, forward);
                }
            }
        }
        //################################
        if(deck[equipped_card - 1] == BANDIT)
        {
            if(bandit_dash_length <= 0.0f and hand_cooldown[equipped_card - 1] <= 0.0f)
            {
                hand_uses[equipped_card - 1] -= 1;
                bandit_dash_length = 100.0f;
                Vector3 forward = Vector3Subtract(camera.target, camera.position);
                forward.y = 0.0f;
                forward = Vector3Normalize(forward);
                bandit_dash_direct = forward;
            }
        }
        //################################
        if(deck[equipped_card - 1] == EWIZ)
        {
            if(hand_attack_cooldown[equipped_card - 1] <= 0.0f and hand_cooldown[equipped_card - 1] <= 0.0f)
            {
                hand_uses[equipped_card - 1] -= 1;
                hand_attack_cooldown[equipped_card - 1] = 20.0f;
                
                Vector3 forward = Vector3Subtract(camera.target, camera.position);
                forward = Vector3Normalize(forward);

                const float arc_angle = 30.0f;
                for(int i = 0; i < 5; i++)
                {
                    float angle = ((arc_angle * 2) / 4.0f) * i - arc_angle;
                    Vector3 direction = Vector3RotateByAxisAngle(forward, {0.0f, 1.0f, 0.0f}, angle * DEG2RAD);

                    Ray ray = {position, direction};

                    int pierce = 3;
                    for(int i = 0; i< 256; i++)
                    {
                        if(enemy_array[i].active)
                        {
                            RayCollision collision = GetRayCollisionCylinder(ray, enemy_array[i].position, enemy_array[i].hitbox_radius, enemy_array[i].height);

                            if(collision.hit)
                            {
                                enemy_array[i].hp -= 10;
                                enemy_array[i].got_hit = 20;
                                pierce -= 1;
                                if(pierce <= 0)
                                {
                                    break;
                                }
                            }
                        }
                    }
                    Vector3 draw_pos = {position.x + direction.x, position.y + direction.y - 0.5f, position.z + direction.z};
                    Lightning* lightning = LoadLightning(lightning_array);
                    if(lightning->active)
                    {
                        lightning->Init(draw_pos, Vector3Add(draw_pos, Vector3Scale(direction, 100.f)));
                    }
                }
            }
        }
        //################################
        if(deck[equipped_card - 1] == LOG)
        {
            if(hand_attack_cooldown[equipped_card - 1] <= 0.0f and hand_cooldown[equipped_card - 1] <= 0.0f)
            {
                hand_uses[equipped_card - 1] -= 1;
                hand_attack_cooldown[equipped_card - 1] = 20.0f;
                Proj* proj = LoadProj(proj_array);
                if(proj)
                {
                    Vector3 forward = Vector3Subtract(camera.target, camera.position);
                    forward = Vector3Normalize(forward);
                    proj->Init(_LOG, position, forward);
                }
            }
        }
        //################################
        if(deck[equipped_card - 1] == BERSERK)
        {
            if(hand_attack_cooldown[equipped_card - 1] <= 0.0f and hand_cooldown[equipped_card - 1] <= 0.0f)
            {
                hand_uses[equipped_card - 1] -= 1;
                hand_attack_cooldown[equipped_card - 1] = 10.0f;
                for(int i = 0; i < 256; i++)
                {
                    if(enemy_array[i].active)
                    {
                        if(PlayerMeleeAttack(enemy_array[i], player_forward, player, 8.0f, 60.0f))
                        {
                            enemy_array[i].got_hit = 20.0f;
                            enemy_array[i].hp -= 20;
                        }
                    }
                }
            }
        }
        //################################

        if(hand_uses[equipped_card - 1] <= 0)
        {
            Card current_card = deck[equipped_card - 1];
            deck[equipped_card - 1] = deck[4];
            deck[4] = deck[5];
            deck[5] = deck[6];
            deck[6] = deck[7];
            deck[7] = current_card;
            hand_cooldown[equipped_card - 1] = 100.0f;

            if(deck[equipped_card - 1] == ICE)
            {
                hand_uses[equipped_card - 1] = ICE_USES;
            }
            if(deck[equipped_card - 1] == FIRE)
            {
                hand_uses[equipped_card - 1] = FIRE_USES;
            }
            if(deck[equipped_card - 1] == DART)
            {
                hand_uses[equipped_card - 1] = DART_USES;
            }
            if(deck[equipped_card - 1] == CURSE)
            {
                hand_uses[equipped_card - 1] = CURSE_USES;
            }
            if(deck[equipped_card - 1] == BANDIT)
            {
                hand_uses[equipped_card - 1] = BANDIT_USES;
            }
            if(deck[equipped_card - 1] == EWIZ)
            {
                hand_uses[equipped_card - 1] = EWIZ_USES;
            }
            if(deck[equipped_card - 1] == LOG)
            {
                hand_uses[equipped_card - 1] = LOG_USES;
            }
            if(deck[equipped_card - 1] == BERSERK)
            {
                hand_uses[equipped_card - 1] = BERSERK_USES;
            }
        }
    }

    if(IsKeyPressed(KEY_LEFT_SHIFT))
    {
        if(dash_cooldown <= 100.0f and bandit_dash_length <= 0.0f)
        {
            dash_cooldown += 100.0f;
            speed = 300.0f;
        }
    }

    if(IsKeyPressed(KEY_ONE))
    {
        equipped_card = 1;
    }
    else if(IsKeyPressed(KEY_TWO))
    {
        equipped_card = 2;
    }
    else if(IsKeyPressed(KEY_THREE))
    {
        equipped_card = 3;
    }
    else if(IsKeyPressed(KEY_FOUR))
    {
        equipped_card = 4;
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

void Player::DrawUI(Texture2D textures[])
{
    Vector2 texture_size = {(float)textures[5].width / 8, (float)textures[5].height};
    for(int i = 0; i < 4; i++)
    {
        DrawOutlineText(TextFormat("%d", hand_uses[i]), 900 + (texture_size.x * 3 * i), 1000, 100, 10, PURPLE, BLACK);
        
        DrawTexturePro(textures[5], {texture_size.x * deck[i], 0, 77, 107}, {800 + (texture_size.x * 3 * i), 1200 - (float)(equipped_card - 1 == i) * 100, texture_size.x * 3, texture_size.y * 3}, {0, 0}, 0.0f, WHITE);
    }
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
    DrawText(TextFormat("%d %d %d %d %d %d %d %d", deck[0], deck[1], deck[2], deck[3], deck[4], deck[5], deck[6], deck[7]), 1000, 50, 50, WHITE);
    DrawText(TextFormat("%f %d %f %d", hand_attack_cooldown[equipped_card - 1], hand_uses[equipped_card - 1], hand_cooldown[equipped_card - 1], equipped_card), 1000, 150, 50, WHITE);
}

void Player::Init(std::mt19937 rng)
{
    this->position = {0, 5, 0};
    this->height = 5.0f;
    this->velocity = {0, 0, 0};
    this->speed = 60.0f;
    this->min_speed = speed;

    this->mouse_pos = {0, 0};
    this->sensitivity = 0.003f;
    this->hitbox_radius = 1.0f;

    this->melee_cooldown = 0.0f;
    this->dash_cooldown = 0.0f;

    this->bandit_dash_length = 0.0f;

    for(int i = 0; i< 4; i++)
    {
        this->text_texture[i] = LoadRenderTexture(200, 200);
    }

    this->hp = 100;
    Card basic_deck[8] = {ICE, FIRE, DART, CURSE, BANDIT, EWIZ, LOG, BERSERK};
    std::shuffle(basic_deck, basic_deck + 8, rng);
    for(int i = 0; i < 8; i++)
    {
        this->deck[i] = basic_deck[i];
    }

    for(int i = 0; i < 4; i++)
    {
        this->hand_cooldown[i] = 0.0f;
    }
    for(int i = 0; i < 4; i++)
    {
        this->hand_attack_cooldown[i] = 0.0f;
    }
    for(int i = 0; i < 4; i++)
    {
        if(deck[i] == ICE)
        {
            this->hand_uses[i] = ICE_USES;
        }
        if(deck[i] == FIRE)
        {
            this->hand_uses[i] = FIRE_USES;
        }
        if(deck[i] == DART)
        {
            this->hand_uses[i] = DART_USES;
        }
        if(deck[i] == CURSE)
        {
            this->hand_uses[i] = CURSE_USES;
        }
        if(deck[i] == BANDIT)
        {
            this->hand_uses[i] = BANDIT_USES;
        }
        if(deck[i] == EWIZ)
        {
            this->hand_uses[i] = EWIZ_USES;
        }
        if(deck[i] == LOG)
        {
            this->hand_uses[i] = LOG_USES;
        }
        if(deck[i] == BERSERK)
        {
            this->hand_uses[i] = BERSERK_USES;
        }
    }
    this->equipped_card = 1;
}
