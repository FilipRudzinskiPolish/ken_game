#include "headers/proj.h"
#include "headers/enemy.h"
#include "headers/player.h"

void Proj::Draw(Camera3D camera, Texture2D textures[])
{
    DrawSphere(position, hitbox_radius, GRAY);
}

void Proj::Move(float dt)
{
    position.x += velocity.x * speed * dt;
    position.y += velocity.y * speed * dt;
    position.z += velocity.z * speed * dt;
}

void Proj::Collision(Enemy enemy_array[], Player &player)
{
    if(friendly)
    {
        for(int i = 0; i< 256; i++)
        {
            if(enemy_array[i].active)
            {
                Vector3 direction = Vector3Subtract(enemy_array[i].position, position);
                float distance = Vector3Length(direction);

                if(distance <= hitbox_radius + enemy_array[i].hitbox_radius)
                {
                    enemy_array[i].hp -= dmg;
                    active = false;
                    break;
                }
            }
        }
    }
    else if(!friendly)
    {
        Vector3 direction = Vector3Subtract(player.position, position);
        float distance = Vector3Length(direction);

        if(distance <= hitbox_radius + player.hitbox_radius)
        {
            player.hp -= dmg;
            active = false;
        }
    }
}

void Proj::Init(ProjType type, Vector3 position, Vector3 velocity)
{
    if(type == BULLET)
    {
        this->position = position;
        this->velocity = velocity;
        this->speed = 10.0f;

        this->hitbox_radius = 1.0f;
        this->friendly = false;
        this->type = type;

        this->dmg = 10;
    }
}
