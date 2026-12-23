#include <raylib.h>
#include <iostream>
#include "headers/game.h"

#define TEXTURE_AMOUNT 10

Vector2 GameMousePos(Vector2 resolution)
{
    return (Vector2){GetMousePosition().x - resolution.x / 2, GetMousePosition().y - resolution.y / 2};
}

int main() {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(GetScreenWidth(), GetScreenHeight(), "game");
    SetTargetFPS(60);
    //ToggleFullscreen();
    RenderTexture2D canvas = LoadRenderTexture(2560, 1440);
    InitAudioDevice();

    Camera3D camera = {0};
    Vector2 resolution;
    Vector2 mouse_pos;

    camera.position = {0.0f, 2.0f, 0.0f};
    camera.target = {0.0f, 2.0f, 1.0f};
    camera.up = {0.0f, 1.0f, 0.0f};
    camera.fovy = 90.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    Texture2D textures[TEXTURE_AMOUNT] = {LoadTexture("graphics/floor.png"),
                             LoadTexture("graphics/goblin.png"),
                             LoadTexture("graphics/arm.png"),
                             LoadTexture("graphics/arena.png"),
                             LoadTexture("graphics/musk.png"),
                             LoadTexture("graphics/cards.png"),
                             LoadTexture("graphics/proj.png"),
                             LoadTexture("graphics/mega.png"),
                             LoadTexture("graphics/hog.png"),
                             LoadTexture("graphics/evo_mega.png")};
    SetTextureWrap(textures[0], TEXTURE_WRAP_REPEAT);
    SetTextureFilter(textures[0], TEXTURE_FILTER_POINT);

    //FLORR STUFF
    Mesh floor_mesh = GenMeshPlane(200.0f, 200.0f, 1, 1);
    for(int i = 0; i < floor_mesh.vertexCount; i++)
    {
        floor_mesh.texcoords[i * 2] *= 10;
        floor_mesh.texcoords[i * 2 + 1] *= 10;
    }

    UpdateMeshBuffer(floor_mesh, 1, floor_mesh.texcoords, floor_mesh.vertexCount * 2 * sizeof(float), 0);
    Model floor_model = LoadModelFromMesh(floor_mesh);
    SetMaterialTexture(&floor_model.materials[0], MATERIAL_MAP_DIFFUSE, textures[0]);
    //WALL STUFF
    Mesh wall_mesh = GenMeshCube(1.0f, 1.0f, 1.0f);
    for(int i = 0; i < wall_mesh.vertexCount; i++)
    {
        wall_mesh.texcoords[i * 2 + 1] = 1.0f - wall_mesh.texcoords[i * 2 + 1];
    }
    UpdateMeshBuffer(wall_mesh, 1, wall_mesh.texcoords, wall_mesh.vertexCount * 2 * sizeof(float), 0);
    Model wall_model = LoadModelFromMesh(wall_mesh);
    Shader wall_shader = LoadShader(0, "src/shaders/wall.fs");

    wall_model.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = textures[3];
    wall_model.materials[0].shader = wall_shader;

    int wall_shader_info[3];
    wall_shader_info[0] = GetShaderLocation(wall_shader, "frame");
    wall_shader_info[1] = GetShaderLocation(wall_shader, "frameCount");
    wall_shader_info[2] = GetShaderLocation(wall_shader, "flipX");
    float frameCount = 3.0f;
    SetShaderValue(wall_shader, wall_shader_info[1], &frameCount, SHADER_UNIFORM_FLOAT);
    
    //SKYBOX STUFF
    Mesh sky_mesh = GenMeshCube(1.0f, 1.0f, 1.0f);
    Model sky_model = LoadModelFromMesh(sky_mesh);

    Image sky_image = LoadImage("graphics/sky.png");
    TextureCubemap sky_cubemap = LoadTextureCubemap(sky_image, CUBEMAP_LAYOUT_AUTO_DETECT);
    UnloadImage(sky_image);

    Shader sky_shader = LoadShader("src/shaders/skybox.vs", "src/shaders/skybox.fs");
    int environment_loc = GetShaderLocation(
        sky_shader,
        "environmentMap"
    );
    sky_shader.locs[SHADER_LOC_MAP_CUBEMAP] = environment_loc;
    sky_model.materials[0].shader = sky_shader;
    sky_model.materials[0].maps[MATERIAL_MAP_CUBEMAP].texture = sky_cubemap;

    Shader billboard_shader = LoadShader(0, "src/shaders/billboard.fs");

    DisableCursor();

    while (!WindowShouldClose()) {

        BeginTextureMode(canvas);
        ClearBackground(BLACK);

        resolution = (Vector2){(float)GetScreenWidth(), (float)GetScreenHeight()};
        mouse_pos = GameMousePos(resolution);
        
        GameLoop(camera, textures, floor_model, sky_model, wall_model, wall_shader_info, wall_shader, billboard_shader, resolution);

        EndTextureMode();
        BeginDrawing();

        //drawing to screen
        Rectangle source = {0, 0, static_cast<float>(canvas.texture.width), static_cast<float>(-canvas.texture.height)};
        Rectangle dest = {0, 0, resolution.x, resolution.y};
        DrawTexturePro(canvas.texture, source, dest, {0, 0}, 0.0f, WHITE);
        //-----

        EndDrawing();
    }
    for(int i = 0; i < TEXTURE_AMOUNT; i++)
    {
        UnloadTexture(textures[i]);
    }
    UnloadModel(floor_model);
    UnloadModel(wall_model);
    UnloadModel(sky_model);
    UnloadShader(sky_shader);
    UnloadShader(wall_shader);
    UnloadShader(billboard_shader);
    UnloadTexture(sky_cubemap);
    UnloadRenderTexture(canvas);
    CloseAudioDevice();

    CloseWindow();
}