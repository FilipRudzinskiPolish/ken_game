#ifndef MELEE_ATTACK_H
#define MELEE_ATTACK_H

#include <raylib.h>
#include <raymath.h>
#include <cmath>

struct Enemy;
struct Player;

bool PlayerMeleeAttack(Enemy &target, Vector3 attack_forward, Player &player, float attack_distance, float attack_angle);

bool EnemyMeleeAttack(Vector3 enemy_position, Vector3 attack_forward, Player &player, float attack_distance, float attack_angle);

void DrawAttackArea(Vector3 position, Vector3 forward, float range, float angle, Color color);

#endif