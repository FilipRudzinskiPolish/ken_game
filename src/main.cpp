#include <raylib.h>
#include "headers/game.h"

#define TEXTURE_AMOUNT 3

int main() {

    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(GetScreenWidth(), GetScreenHeight(), "game");
    SetTargetFPS(60);
    //ToggleFullscreen();
    RenderTexture2D canvas = LoadRenderTexture(2560, 1440);
    InitAudioDevice();

    Camera3D camera = {0};

    camera.position = {0.0f, 2.0f, 0.0f};
    camera.target = {0.0f, 2.0f, 1.0f};
    camera.up = {0.0f, 1.0f, 0.0f};
    camera.fovy = 90.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    Texture2D textures[TEXTURE_AMOUNT] = {LoadTexture("graphics/floor.png"),
                             LoadTexture("graphics/goblin.png"),
                             LoadTexture("graphics/arm.png")};
    SetTextureWrap(textures[0], TEXTURE_WRAP_REPEAT);
    SetTextureFilter(textures[0], TEXTURE_FILTER_POINT);

    //FLORR STUFF
    Mesh floor_mesh = GenMeshPlane(100.0f, 100.0f, 1, 1);
    for(int i = 0; i < floor_mesh.vertexCount; i++)
    {
        floor_mesh.texcoords[i * 2] *= 10;
        floor_mesh.texcoords[i * 2 + 1] *= 10;
    }

    UpdateMeshBuffer(floor_mesh, 1, floor_mesh.texcoords, floor_mesh.vertexCount * 2 * sizeof(float), 0);

    Model floor_model = LoadModelFromMesh(floor_mesh);
    SetMaterialTexture(&floor_model.materials[0], MATERIAL_MAP_DIFFUSE, textures[0]);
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

    DisableCursor();

    while (!WindowShouldClose()) {

        BeginTextureMode(canvas);
        ClearBackground(BLACK);
        
        GameLoop(camera, textures, floor_model, sky_model);

        EndTextureMode();
        BeginDrawing();

        //drawing to screen
        Rectangle source = {0, 0, static_cast<float>(canvas.texture.width), static_cast<float>(-canvas.texture.height)};
        Rectangle dest = {0, 0, 2560, 1440};
        DrawTexturePro(canvas.texture, source, dest, {0, 0}, 0.0f, WHITE);
        //-----

        EndDrawing();
    }
    for(int i = 0; i < TEXTURE_AMOUNT; i++)
    {
        UnloadTexture(textures[i]);
    }
    UnloadModel(floor_model);
    UnloadModel(sky_model);
    UnloadShader(sky_shader);
    UnloadTexture(sky_cubemap);
    UnloadRenderTexture(canvas);
    CloseAudioDevice();

    CloseWindow();
}