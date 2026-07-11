#ifndef BULLET_H
#define BULLET_H

#include "deck.h"
#include "enemy.h"
#include "enemy2.h"
#include "player.h"
#include <stdbool.h>
#include <graphics.h>

#define MAX_BULLET 20
typedef enum {
    BULLET_PLAYER,
    BULLET_ENEMY
} BulletType;

typedef struct {
    int x, y;
    int r;
    int dmg;
    BulletType type;
    bool active;
} Bullet;

extern Bullet bulletList[MAX_BULLET];

void InitBulletAll();
void CreateBullet(int x, int y, int damage, BulletType t);
void UpdateDrawBullet();

#endif