#include "enemy.h"
#include "player.h"
#include "bullet.h"
#include <stdio.h>

Enemy enemy;

void InitEnemy() {
    enemy.maxHp = 80;
    enemy.hp = enemy.maxHp;
    enemy.strength = 0;
    enemy.x = 850;
    enemy.y = 100;
    enemy.w = 180;
    enemy.h = 180;
    enemy.isAlive = true;
    enemy.shield = 0;
    enemy.turn = 1;

    loadimage(&enemy.imgEnemy, _T("./src/Interceptor.png"), enemy.w, enemy.h, true);
    NextEnemyIntent();
}

void NextEnemyIntent() {
    if (!enemy.isAlive) return;

    if (enemy.turn == 1) {
        enemy.intentType = 0;
        enemy.intentDamage = 8;
    }
    else if (enemy.turn % 2 == 0) {
        enemy.intentType = 1;
    }
    else {
        enemy.intentType = 0;
        enemy.intentDamage = 8 + enemy.strength;
    }
}

void ExecuteEnemyIntent() {
    if (!enemy.isAlive) return;

    if (enemy.intentType == 0) {
        CreateBullet(enemy.x, enemy.y + 40, enemy.intentDamage, BULLET_ENEMY);
    }
    else {
        enemy.shield = 7;
        enemy.strength += 3;
        PlayerResetTurn();
    }
    enemy.turn++;
}

void EnemyAttack(int dmg) {
    if (player.hp <= 0) return;

    if (player.shield > 0) {
        if (player.shield >= dmg) {
            player.shield -= dmg;
            dmg = 0;
        }
        else {
            dmg -= player.shield;
        }
    }
    else {
        dmg = dmg;
    }
    player.hp -= dmg;
    if (player.hp < 0) player.hp = 0;
}

void ClearEnemyShield() {
    enemy.shield = 0;
}

void DrawEnemyUI() {
    if (!enemy.isAlive) return;

    putimage(enemy.x, enemy.y, enemy.w, enemy.h, &enemy.imgEnemy, 0, 0);

    // 敌人外观
    int barX = enemy.x;
    int barY = enemy.y + 185;
    int barW = enemy.w;
    int barH = 18;

    setfillcolor(BLACK);
    solidrectangle(barX, barY, barX + barW, barY + barH);
    setlinecolor(WHITE);
    rectangle(barX, barY, barX + barW, barY + barH);

    float hpPer = (float)enemy.hp / enemy.maxHp;
    setfillcolor(GREEN);
    solidrectangle(barX, barY, barX + barW * hpPer, barY + barH);

    setcolor(WHITE);
    setfont(20, 0, _T("微软雅黑"));
    char hpTxt[30];
    sprintf_s(hpTxt, "拦截器 %d/%d", enemy.hp, enemy.maxHp);
    outtextxy(barX + 5, barY + 22, hpTxt);

    if (enemy.shield > 0) {
        setcolor(RGB(100, 255, 255));
        setfont(22, 0, _T("微软雅黑"));
        char shieldTxt[30];
        sprintf_s(shieldTxt, "护盾: %d", enemy.shield);
        outtextxy(enemy.x + 190, enemy.y + 200, shieldTxt);
    }

    if(enemy.strength > 0){
        setcolor(YELLOW);
        char strTxt[20];
        sprintf_s(strTxt, "火力:%d", enemy.strength);
        outtextxy(enemy.x + 10, enemy.y + 225, strTxt);

        setbkmode(TRANSPARENT);
        setcolor(WHITE);
        setfont(18, 0, _T("微软雅黑"));
        outtextxy(enemy.x + 10, enemy.y + 250, _T("火力：造成伤害时，额外造成等同于火力值的伤害"));
    }
}

// 绘制意图
void DrawEnemyIntent() {
    if (!enemy.isAlive) return;

    int x = enemy.x + 35;
    int y = enemy.y - 45;

    setfillcolor(RGB(40, 40, 40));
    solidroundrect(x - 10, y, x + 120, y + 35, 8, 8);
    setlinecolor(RGB(255, 210, 0));
    rectangle(x - 10, y, x + 120, y + 35);

    setcolor(WHITE);
    setfont(21, 0, _T("微软雅黑"));
    char txt[50];

    if (enemy.intentType == 0) {
        sprintf_s(txt, "攻击 %d", enemy.intentDamage);
    }
    else {
        sprintf_s(txt, "护盾+7 火力+3");
    }
    outtextxy(x, y + 5, txt);
}