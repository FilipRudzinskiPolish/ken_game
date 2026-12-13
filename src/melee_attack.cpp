#include "headers/melee_attack.h"
#include "headers/player.h"
#include "headers/enemy.h"

bool PlayerMeleeAttack(Enemy &target, Vector3 attack_forward, Player &player, float attack_distance, float attack_angle)
{
    Vector3 direction = Vector3Subtract(target.position, player.position);
    direction.y = 0.0f;
    float distance = Vector3Length(direction);

    if(distance <= attack_distance + target.hitbox_radius and distance > target.hitbox_radius)
    {
        direction = Vector3Normalize(direction);
        float dot = Vector3DotProduct(attack_forward, direction);
        dot = Clamp(dot, -1.0f, 1.0f);
        float minimum_dot = (attack_angle / 2.0f) * DEG2RAD;

        float enemy_angle = acosf(dot);
        float enemy_angular_radius_shit = asinf(Clamp(target.hitbox_radius / distance, 0.0f, 1.0f));

        if(enemy_angle <= minimum_dot + enemy_angular_radius_shit)
        {
            return true;
        }
    }
    else if(distance <= target.hitbox_radius)
    {
        return true;
    }
    return false;
}

bool EnemyMeleeAttack(Vector3 enemy_position, Vector3 attack_forward, Player &player, float attack_distance, float attack_angle)
{
    Vector3 direction = Vector3Subtract(player.position, enemy_position);
    direction.y = 0.0f;
    float distance = Vector3Length(direction);

    if(distance <= attack_distance + player.hitbox_radius and distance > player.hitbox_radius)
    {
        direction = Vector3Normalize(direction);
        float dot = Vector3DotProduct(attack_forward, direction);
        dot = Clamp(dot, -1.0f, 1.0f);
        float minimum_dot = (attack_angle / 2.0f) * DEG2RAD;

        float player_angle = acosf(dot);
        float player_angular_radius_shit = asinf(Clamp(player.hitbox_radius / distance, 0.0f, 1.0f));

        if(player_angle <= minimum_dot + player_angular_radius_shit)
        {
            return true;
        }
    }
    else if(distance <= player.hitbox_radius)
    {
        return true;
    }
    return false;
}

void DrawAttackArea(Vector3 position, Vector3 forward, float range, float angle, Color color)
{
    float direction_angle = atan2f(forward.z, forward.x);
    float half_angle = (angle / 2.0f) * DEG2RAD;
    int segments = 50;
    Vector3 previous = position;
    for(int i = 0; i <= segments; i++)
    {
        float current_angle = direction_angle - half_angle + (angle * DEG2RAD) * i / segments;
        Vector3 point = {position.x + cosf(current_angle) * range, position.y, position.z + sinf(current_angle) * range};
        DrawLine3D(position, point, color);
        if(i > 0)
        {
            DrawLine3D(previous, point, color);
        }
        previous = point;
    }
}