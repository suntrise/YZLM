#include "enemy2.h"
#include "player.h"
#include "bullet.h"
#include <stdio.h>

Enemy2 enemy2;

void InitEnemy2() {
    enemy2.maxHp = 60;
    enemy2.hp = enemy2.maxHp;
    enemy2.strength = 0;
    enemy2.x = 850;
    enemy2.y = 100;
    enemy2.w = 180;
    enemy2.h = 180;

    // 替换为小行星贴图
    loadimage(&enemy2.imgEnemy, _T("./src/asteroid_belt.png"), enemy2.w, enemy2.h, true);

    enemy2.isAlive = true;
    enemy2.shield = 0;
    enemy2.turn = 1;
    enemy2.damageLayer = 0;
    enemy2.enemyAttackHalf = false;

    NextEnemy2Intent();
}

void NextEnemy2Intent() {
    if (!enemy2.isAlive) return;

    if (enemy2.turn == 1) {
        enemy2.intentType = 0;
        enemy2.intentDamage = 4;
        enemy2.attackTimes = 2;
    }
    else if (enemy2.turn % 2 == 0) {
        enemy2.intentType = 1; // 加火力
    }
    else {
        enemy2.intentType = 0;
        enemy2.intentDamage = 4 + enemy2.strength;
        enemy2.attackTimes = 2;
    }
}

void Enemy2Attack(int dmg) {
    if (player.hp <= 0) return;

    if (player.shield > 0) {
        if (player.shield >= dmg) {
            player.shield -= dmg;
            dmg = 0;
        }
        else {
            dmg -= player.shield;
            AddDamageLayer();
        }
    }
    else {
        dmg = dmg;
        AddDamageLayer();
    }
    player.hp -= dmg;
    if (player.hp < 0) player.hp = 0;
}

void ExecuteEnemy2Intent() {
    if (!enemy2.isAlive) return;

    if (enemy2.intentType == 0) {
        if (enemy2.enemyAttackHalf) enemy2.intentDamage = enemy2.intentDamage / 2;
        while(enemy2.attackTimes > 0) {
            enemy2.attackTimes--;
            CreateBullet(enemy2.x, enemy2.y + enemy2.attackTimes * 40, enemy2.intentDamage, BULLET_ENEMY);
        }
    }
    else {
        enemy2.strength += 2;
        PlayerResetTurn();
    }
    enemy2.enemyAttackHalf = false;
    enemy2.turn++;
}

// 增加玩家损坏层数
void AddDamageLayer() {
    player.damageLayer++;
}

// 获取损坏层数
int GetDamageLayer() {
    return player.damageLayer;
}

void DrawEnemy2UI() {
    if (!enemy2.isAlive) return;

    putimage(enemy2.x, enemy2.y, enemy2.w, enemy2.h, &enemy2.imgEnemy, 0, 0);

    // 血条绘制
    int barX = enemy2.x;
    int barY = enemy2.y + 205;
    int barW = enemy2.w;
    int barH = 18;

    setfillcolor(BLACK);
    solidrectangle(barX, barY, barX + barW, barY + barH);
    setlinecolor(WHITE);
    rectangle(barX, barY, barX + barW, barY + barH);

    float hpPer = (float)enemy2.hp / enemy2.maxHp;
    setfillcolor(GREEN);
    solidrectangle(barX, barY, barX + barW * hpPer, barY + barH);

    setcolor(WHITE);
    setfont(20, 0, _T("微软雅黑"));
    char hpTxt[30];
    sprintf_s(hpTxt, "小行星阻拦带 %d/%d", enemy2.hp, enemy2.maxHp);
    outtextxy(barX + 5, barY - 22, hpTxt);

    char dmgTxt[100];
    sprintf_s(dmgTxt, "技能：攻击使玩家失去生命时，赋予一层损坏");
    outtextxy(barX + 5, barY + 32, dmgTxt);
}

// 绘制意图
void DrawEnemy2Intent() {
    if (!enemy2.isAlive) return;

    int x = enemy2.x + 35;
    int y = enemy2.y - 45;

    setfillcolor(RGB(40, 40, 40));
    solidroundrect(x, y, x + 180, y + 35, 8, 8);
    setlinecolor(RGB(255, 210, 0));
    rectangle(x, y, x + 180, y + 35);

    setcolor(WHITE);
    setfont(21, 0, _T("微软雅黑"));
    char txt[50];

    if ((enemy2.turn + 1) % 2 == 0) {
        int realDmg = enemy2.intentDamage;
        if (enemy2.enemyAttackHalf == true) realDmg = enemy2.intentDamage / 2;
        sprintf_s(txt, "攻击 %d 点 x %d", realDmg, enemy2.attackTimes);
    }
    else {
        sprintf_s(txt, "火力 + 2");
    }
    outtextxy(x + 8, y + 5, txt);
}