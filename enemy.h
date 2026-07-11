#ifndef ENEMY_H
#define ENEMY_H

#include <graphics.h>
#include <stdbool.h>

#define MAX_BULLET 20

typedef struct {
    int hp;
    int maxHp;
    int strength;     // 力量
    int x, y, w, h;
    bool isAlive;
    int shield;       // 敌人护盾
    int intentType;   // 0=攻击  1=护盾+力量
    int intentDamage; // 攻击数值
    int turn;         // 当前回合数
    IMAGE imgEnemy;

} Enemy;

extern Enemy enemy;

void InitEnemy();
void DrawEnemyUI();
void DrawEnemyIntent();
void NextEnemyIntent();    // 下一回合意图
void ExecuteEnemyIntent(); // 执行当前意图
void ClearEnemyShield();  // 清空敌人护盾（一回合）
void EnemyAttack(int dmg); // 敌人攻击玩家

#endif