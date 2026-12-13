#include "headers/game.h"
#include "headers/player.h"
#include "headers/enemy.h"
#include "headers/load_object.h"

GameState game_state = MENU;
Player player;

Enemy enemy_array[256];

void GameLoop(Camera3D &camera, Texture2D textures[], Model floor_model, Model sky_model)
{
    float dt = GetFrameTime();

    if(game_state == MENU)
    {
        DrawRectangle(0, 0, 2560, 1440, BLUE);
        DrawText("cool game", 1000, 500, 100, WHITE);

        if(IsKeyPressed(KEY_SPACE))
        {
            player.Init();

            for(int i = 0; i < 256; i++)
            {
                enemy_array[i].active = false;
            }

            Enemy* enemy = LoadEnemy(enemy_array);
            if(enemy)
            {
                enemy->Init(MELEE);
            }

            game_state = INGAME;
        }
    }

    else if(game_state == INGAME)
    {
        player.Move(camera, dt);
        player.Action(enemy_array, camera, player, dt);

        BeginMode3D(camera);

        rlDisableBackfaceCulling();
        rlDisableDepthMask();
        DrawModel(sky_model, camera.position, 1.0f, WHITE);
        rlEnableDepthMask();
        rlEnableBackfaceCulling();

        DrawModel(floor_model, {0.0f, 0.0f, 0.0f}, 1.0f, WHITE);

        for(int i = 0; i < 256; i++)
        {
            if(enemy_array[i].active)
            {
                enemy_array[i].Passive();
                if(enemy_array[i].active)
                {
                    enemy_array[i].Move(dt, player);
                    enemy_array[i].Action(dt, player);
                    enemy_array[i].Draw(textures, camera, player, dt);
                }
            }
        }

        player.ViewAction(camera);

        EndMode3D();

        player.Draw(dt, textures);

        DrawText(TextFormat("x: %f z: %f", player.position.x, player.position.z), 50, 50, 50, WHITE);

        DrawCircle(1280, 720, 3, WHITE);

        if(player.hp <= 0)
        {
            game_state = MENU;
        }
    }
}