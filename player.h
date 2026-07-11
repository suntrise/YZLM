#ifndef PLAYER_H
#define PLAYER_H

#include <graphics.h>

// 玩家属性结构体
typedef struct {
    int x;
    int y;
    int w;
    int h;
    int hp;             // 当前血量
    int maxHp;          // 最大血量
    int shield;         // 护盾
    int curPower;       // 当前能量
    int maxPower;       // 最大能量
    int damageLayer;    // 损坏层数（新增）
    bool burstBuff;     // 爆发buff（新增）

    IMAGE imgPlayer;
} Player;

// 全局玩家对象
extern Player player;

// 初始化玩家
void InitPlayer();

// 绘制玩家UI（血量、护盾）
void DrawPlayerUI();

// 玩家受到伤害（先扣护盾，再扣血）
void PlayerTakeDamage(int damage);

// 玩家恢复血量
void PlayerHeal(int amount);

// 玩家获得护盾
void PlayerAddShield(int amount);

// 重置本回合状态（Power、临时buff）
void PlayerResetTurn();
void ClearPlayerShield();

// 损坏层数相关
void AddDamageLayer();
void ClearBurstBuff();

#endif