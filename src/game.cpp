#include "headers/game.h"
#include "headers/player.h"
#include "headers/enemy.h"
#include "headers/load_object.h"
#include "headers/proj.h"
#include "headers/lightning.h"

GameState game_state = MENU;
Player player;

Enemy enemy_array[256];
Proj proj_array[256];
Lightning lightning_array[10];

std::random_device rd;
std::mt19937 rng(rd());
std::uniform_int_distribution<int> dist(1, 4);

int wave;

void GameLoop(Camera3D &camera, Texture2D textures[], Model floor_model, Model sky_model, Model wall_model, int wall_shader_info[], Shader wall_shader, Shader billboard_shader, Vector2 resolution)
{
    float dt = GetFrameTime();

    if(game_state == MENU)
    {
        DrawRectangle(0, 0, 2560, 1440, BLUE);
        DrawText("cool game", 1000, 500, 100, WHITE);

        if(IsKeyPressed(KEY_SPACE))
        {
            player.Init(rng);

            for(int i = 0; i < 256; i++)
            {
                enemy_array[i].active = false;
            }
            for(int i = 0; i < 256; i++)
            {
                proj_array[i].active = false;
            }
            for(int i = 0; i < 10; i++)
            {
                lightning_array[i].active = false;
            }

            game_state = INGAME;
            wave = 0;
        }
    }

    else if(game_state == INGAME)
    {
        bool empty = true;
        for(int i = 0; i <256; i++)
        {
            if(enemy_array[i].active)
            {
                empty = false;
                break;
            }
        }
        if(empty)
        {
            wave += 1;
            for(int i = 0; i < wave * 2 + 2;i++)
            {
                Enemy* enemy;
                enemy = LoadEnemy(enemy_array);
                if(enemy)
                {

                    enemy->Init((EnemyType)dist(rng));
                }
            }
        }

        player.Move(camera, dt);
        player.Action(enemy_array, camera, player, dt, proj_array, lightning_array);

        BeginMode3D(camera);

        rlDisableBackfaceCulling();
        rlDisableDepthMask();
        DrawModel(sky_model, camera.position, 1.0f, WHITE);
        rlEnableDepthMask();
        rlEnableBackfaceCulling();

        DrawModel(floor_model, {0.0f, 0.0f, 0.0f}, 1.0f, WHITE);
        float floor_size = 200.0f;
        float wall_height = 80.0f;
        float thickness = 0.01f;

        //RIGHT WALL
        float frame = 2.0f;
        SetShaderValue(wall_shader, wall_shader_info[0], &frame, SHADER_UNIFORM_FLOAT);
        DrawModelEx(wall_model, {0, wall_height/2, floor_size/2}, {0, 1, 0}, 0, {floor_size, wall_height, thickness}, WHITE);
        //LEFT WALL
        frame = 2.0f;
        float flipX = 1.0f;
        SetShaderValue(wall_shader, wall_shader_info[2], &flipX, SHADER_ATTRIB_FLOAT);
        SetShaderValue(wall_shader, wall_shader_info[0], &frame, SHADER_UNIFORM_FLOAT);
        DrawModelEx(wall_model, {0, wall_height/2, -floor_size/2}, {0, 1, 0}, 0, {floor_size, wall_height, thickness}, WHITE);
        //BACK WALL
        frame = 0.0f;
        flipX = 0.0f;
        SetShaderValue(wall_shader, wall_shader_info[2], &flipX, SHADER_ATTRIB_FLOAT);
        SetShaderValue(wall_shader, wall_shader_info[0], &frame, SHADER_UNIFORM_FLOAT);
        DrawModelEx(wall_model, {-floor_size/2, wall_height/2, 0}, {0, 1, 0}, 90, {floor_size, wall_height, thickness}, WHITE);
        //FRONT WALL
        frame = 1.0f;
        SetShaderValue(wall_shader, wall_shader_info[0], &frame, SHADER_UNIFORM_FLOAT);
        DrawModelEx(wall_model, {floor_size/2, wall_height/2, 0}, {0, 1, 0}, 90, {floor_size, wall_height, thickness}, WHITE);

        BeginShaderMode(billboard_shader);
        for(int i = 0; i < 256; i++)
        {
            if(proj_array[i].active)
            {
                proj_array[i].Move(dt);
                proj_array[i].Collision(enemy_array, player);
                proj_array[i].Draw(camera, textures, dt);
            }
        }

        for(int i = 0; i < 256; i++)
        {
            if(enemy_array[i].active)
            {
                enemy_array[i].Passive(dt, player);
                if(enemy_array[i].active)
                {
                    enemy_array[i].Move(dt, player);
                    enemy_array[i].Action(dt, player, proj_array);
                    enemy_array[i].Draw(textures, camera, player, dt);
                }
            }
        }
        EndShaderMode();

        for(int i = 0; i < 10; i++)
        {
            if(lightning_array[i].active)
            {
                lightning_array[i].Passive(dt);
                lightning_array[i].Draw();
            }
        }

        player.ViewAction(camera);

        EndMode3D();

        player.Draw(dt, textures);
        player.DrawUI(textures);

        DrawText(TextFormat("x: %f z: %f", player.position.x, player.position.z), 50, 50, 50, WHITE);

        DrawCircle(1280, 720, 3, WHITE);

        if(player.hp <= 0)
        {
            game_state = MENU;
        }
    }
}