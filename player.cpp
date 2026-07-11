#include "player.h"
#include <stdio.h>

Player player;

void InitPlayer() {
    player.x = 80;
    player.y = 280;
    player.w = 180;
    player.h = 180;
    player.maxHp = 100;
    player.hp = player.maxHp;
    player.shield = 0;
    player.maxPower = 3;
    player.curPower = 3;
    player.damageLayer = 0; // 初始化损坏层数
    player.burstBuff = false; // 初始化爆发buff

    loadimage(&player.imgPlayer, _T("./src/spaceship.png"), player.w, player.h, true);

}

void DrawPlayerUI() {
    int barW = 250;
    int barH = 22;

    putimage(player.x, player.y-180, player.w, player.h, &player.imgPlayer, 0, 0);

    setfillcolor(BLACK);
    solidrectangle(player.x, player.y, player.x + barW, player.y + barH);
    setlinecolor(WHITE);
    rectangle(player.x, player.y, player.x + barW, player.y + barH);

    float hpPer = (float)player.hp / player.maxHp;
    setfillcolor(RED);
    solidrectangle(player.x, player.y, player.x + barW * hpPer, player.y + barH);

    setcolor(WHITE);
    setfont(20, 0, _T("微软雅黑"));
    char hpTxt[30];
    sprintf_s(hpTxt, "玩家 %d/%d", player.hp, player.maxHp);
    outtextxy(player.x + 5, player.y + 25, hpTxt);

    if (player.shield > 0) {
        setcolor(RGB(100, 200, 255));
        char shieldTxt[20];
        sprintf_s(shieldTxt, "护盾:%d", player.shield);
        outtextxy(player.x + barW + 10, player.y, shieldTxt);
    }

    // 损坏层数显示
    setfont(20, 0, _T("微软雅黑"));
    char buf[64];
    setcolor(RGB(255, 80, 80));
    if (player.damageLayer > 0) {
        sprintf_s(buf, "损坏层数：%d（攻击-%d）", player.damageLayer, player.damageLayer);
        outtextxy(player.x, player.y + 60, buf);
    }
}

/*
void PlayerTakeDamage(int dmg) {
    if (player.hp <= 0) return;

    int oldShield = player.shield;
    if (player.shield > 0) {
        if (player.shield >= dmg) {
            player.shield -= dmg;
            dmg = 0;
        }
        else {
            dmg -= player.shield;
            player.shield = 0;
            // 突破护盾时，增加一层损坏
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
*/

void PlayerHeal(int amount) {
    player.hp += amount;
    if (player.hp > player.maxHp)
        player.hp = player.maxHp;
}

void PlayerAddShield(int amount) {
    player.shield += amount;
}

void ClearPlayerShield() {
    player.shield = 0;
}

void PlayerResetTurn() {
    player.curPower = player.maxPower;
    player.shield = 0;
    player.burstBuff = false;
}