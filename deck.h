#ifndef DECK_H
#define DECK_H

#include "card.h"

#define MAX_CARDS 30

extern int currentLevel;
extern Card deck[MAX_CARDS];
extern Card hand[MAX_CARDS];
extern Card discard[MAX_CARDS];
extern int deckCount;
extern int handCount;
extern int discardCount;
extern bool isDragging;
extern int dragIndex;

void InitDeck();
void AddRound2ExtraCard(); // 第二关新增两张牌
void DrawDeckUI(int x, int y); // 绘制抽牌堆
void DrawDiscardUI(int x, int y); // 绘制弃牌堆
void DrawHand();// 绘制手牌
void Draw5Cards();
void ShuffleDiscardToDeck();
void PlaySelectedCardByIndex(int idx);
void CardAttack(int dmg);
void EndTurnDiscardAll();

#endif