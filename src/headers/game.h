#ifndef GAME_H
#define GAME_H

#include <raylib.h>
#include <rlgl.h>
#include <algorithm>
#include <random>

struct Player;

enum GameState
{
    MENU,
    INGAME,
    LOSE
};

void GameLoop(Camera3D &camera, Texture2D textures[], Model floor_model, Model sky_model, Model wall_model, int wall_shader_info[], Shader wall_shader, Shader billboard_shader, Vector2 resolution);

#endif