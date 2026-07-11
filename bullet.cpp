#include "bullet.h"
#include <stdio.h>

Bullet bulletList[MAX_BULLET];
bool enemyDamageHalf = false; // 干扰牌标记

void InitBulletAll()
{
    for (int i = 0; i < MAX_BULLET; i++)
    {
        bulletList[i].active = false;
        bulletList[i].r = 20;
    }
}

void CreateBullet(int x, int y, int damage, BulletType t)
{
    for (int i = 0; i < MAX_BULLET; i++)
    {
        if (!bulletList[i].active)
        {
            bulletList[i].x = x;
            bulletList[i].y = y;
            bulletList[i].dmg = damage;
            bulletList[i].type = t;
            bulletList[i].active = true;
            break;
        }
    }
}

void UpdateDrawBullet()
{
    for (int i = 0; i < MAX_BULLET; i++)
    {
        Bullet* b = &bulletList[i];
        if (!b->active) continue;

        if (b->type == BULLET_PLAYER) { // 玩家攻击
            setfillcolor(YELLOW);
            b->x += 80;
            if (currentLevel == 1) { // 第一关
                if (enemy.isAlive && b->x >= enemy.x && b->x <= enemy.x + enemy.w && b->y >= enemy.y && b->y <= enemy.y + enemy.h)
                {
                    CardAttack(b->dmg);
                    b->active = false;
                    continue;
                }
            }
            else if (currentLevel == 2) { // 第二关
                if (enemy2.isAlive && b->x >= enemy2.x && b->x <= enemy2.x + enemy2.w && b->y >= enemy2.y && b->y <= enemy2.y + enemy2.h)
                {
                    CardAttack(b->dmg);
                    b->active = false;
                    continue;
                }
            }
            if (b->x > 1300) b->active = false;
        }
        else if (b->type == BULLET_ENEMY)
        {// 敌人攻击
            setfillcolor(RED);
            b->x -= 80;
            if (currentLevel == 1) { // 第一关
                if (b->x <= player.x + 50) {
                    EnemyAttack(b->dmg);
                    PlayerResetTurn();
                    enemyDamageHalf = false;
                    b->active = false;
                    continue;
                }
                if (b->x < -20) {
                    b->active = false;
                }
            }
            else if (currentLevel == 2) { // 第二关
                if (b->x <= player.x + 50) {
                    Enemy2Attack(b->dmg);
                    if (enemy2.attackTimes == 0) {
                        PlayerResetTurn();
                    }
                    enemy2.enemyAttackHalf = false;
                    b->active = false;
                    continue;
                }
                if (b->x < -20) {
                    b->active = false;
                }
            }
        }
        solidcircle(b->x, b->y, b->r);
    }
}