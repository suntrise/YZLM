#ifndef ENEMY2_H
#define ENEMY2_H

#include <graphics.h>
#include <stdbool.h>

typedef struct {
    int hp;
    int maxHp;
    int strength;
    int x, y, w, h;
    bool isAlive;
    int shield;       // 护盾
    int intentType;   // 0=多次攻击  1=加火力
    int intentDamage; // 单次攻击数值
    int attackTimes;  // 攻击次数
    int turn;         // 当前回合数
    int damageLayer;  // 玩家损坏层数
    bool enemyAttackHalf; // 敌人是否被干扰

    IMAGE imgEnemy;

} Enemy2;

extern Enemy2 enemy2;

void InitEnemy2();
void DrawEnemy2UI();
void DrawEnemy2Intent();
void Enemy2Attack(int dmg); // 敌人 2 攻击玩家
void NextEnemy2Intent();    // 下一回合意图
void ExecuteEnemy2Intent(); // 执行当前意图
void AddDamageLayer();      // 增加玩家损坏层数
int GetDamageLayer();       // 获取损坏层数

#endif