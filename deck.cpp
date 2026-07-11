#include "deck.h"
#include "card.h"
#include "player.h"
#include "enemy.h"
#include "enemy2.h"
#include "bullet.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

Card deck[MAX_CARDS];
Card hand[MAX_CARDS];
Card discard[MAX_CARDS];
int deckCount = 0;
int handCount = 0;
int discardCount = 0;
bool isDragging = false;
int dragIndex = -1;

void ShuffleDeck() {
	static bool inited = false;
	if (!inited) {
		srand((unsigned)time(NULL));
		inited = true;
	}
	if (deckCount <= 0) return;

	for (int i = 0; i < deckCount; i++) {
		int r = rand() % deckCount;
		Card temp = deck[i];
		deck[i] = deck[r];
		deck[r] = temp;
	}
}

void InitDeck() {
	int idx = 0;
	for (int i = 0; i < 5; i++, idx++) {
		deck[idx].w = 160;
		deck[idx].h = 240;
		deck[idx].cost = 1;
		deck[idx].inHand = false;
		deck[idx].selected = false;
		deck[idx].type = CARD_ATTACK;
		strcpy_s(deck[idx].name, "射击");
		// strcpy_s(deck[idx].desc, "造成12点伤害");
		deck[idx].color = RGB(250, 100, 100);
		LoadCardPic(&deck[idx], ".\\src\\fire.png");
	}
	for (int i = 0; i < 4; i++, idx++) {
		deck[idx].w = 160;
		deck[idx].h = 240;
		deck[idx].cost = 1;
		deck[idx].inHand = false;
		deck[idx].selected = false;
		deck[idx].type = CARD_DEFENSE;
		strcpy_s(deck[idx].name, "防御");
		// strcpy_s(deck[idx].desc, "获得 10 点护盾");
		deck[idx].color = RGB(100, 180, 255);
		LoadCardPic(&deck[idx], ".\\src\\defense.png");
	}

	deckCount = idx;
	ShuffleDeck();
}

void AddRound2ExtraCard() {
	int idx = deckCount;
	for (int i = 0; i < 1; i++, idx++) {
		deck[idx].w = 160; 
		deck[idx].h = 240;
		deck[idx].cost = 1; 
		deck[idx].inHand = false; 
		deck[idx].selected = false;
		deck[idx].type = CARD_BURST;
		strcpy_s(deck[idx].name, "爆发");
		// strcpy_s(deck[idx].desc, "本回合内，下一张攻击牌造成双倍伤害");
		deck[idx].color = RGB(255, 165, 0);
		LoadCardPic(&deck[idx], ".\\src\\burst.png");
	}
	// 干扰
	for (int i = 0; i < 1; i++, idx++) {
		deck[idx].w = 160; 
		deck[idx].h = 240;
		deck[idx].cost = 1; 
		deck[idx].inHand = false; 
		deck[idx].selected = false;
		deck[idx].type = CARD_DISTURB;
		strcpy_s(deck[idx].name, "干扰");
		// strcpy_s(deck[idx].desc, "本回合敌人造成的伤害减半");
		deck[idx].color = RGB(128, 0, 128);
		LoadCardPic(&deck[idx], ".\\src\\disturb.png");
	}
	deckCount = idx;
	ShuffleDeck();
}

void DrawDeckUI(int x, int y) {
	int w = 60, h = 100;
	setfillcolor(RGB(200, 50, 50));
	setlinecolor(WHITE);
	setlinestyle(PS_SOLID, 3);
	solidroundrect(x, y, x + w, y + h, 15, 15);
	setcolor(WHITE);
	char num[10];
	sprintf_s(num, "%d", deckCount);
	outtextxy(x + 20, y + 30, num);
}

void DrawDiscardUI(int x, int y) {
	int w = 60, h = 100;
	setfillcolor(RGB(100, 100, 100));
	setlinecolor(WHITE);
	solidroundrect(x, y, x + w, y + h, 15, 15);
	setcolor(WHITE);
	char num[10];
	sprintf_s(num, "%d", discardCount);
	outtextxy(x + 20, y + 30, num);
}

void DrawHand() {
	int startX = 200, startY = 480, gap = 170;
	for (int i = 0; i < handCount; i++) {
		if (!isDragging || i != dragIndex) {
			hand[i].x = startX + i * gap;
			hand[i].y = startY;
		}
		DrawCard(hand[i]);
	}
}

void ShuffleDiscardToDeck() {
	if (discardCount == 0) return;

	for (int i = 0; i < discardCount; i++) {
		deck[i] = discard[i];
	}
	deckCount = discardCount;
	discardCount = 0;
	ShuffleDeck();
}

void DrawOneCardToHand() {
	if (deckCount <= 0)
		ShuffleDiscardToDeck();

	int r = rand() % deckCount;
	hand[handCount++] = deck[r];

	for (int i = r; i < deckCount - 1; i++)
		deck[i] = deck[i + 1];

	deckCount--;
	hand[handCount - 1].selected = false;
}

void Draw5Cards() {
	handCount = 0;
	for (int i = 0; i < 5; i++) {
		DrawOneCardToHand();
	}
}

// 卡牌效果
void PlaySelectedCardByIndex(int idx) {
	if (idx < 0 || idx >= handCount) return;
	if (hand[idx].cost > player.curPower) return;

	player.curPower -= hand[idx].cost;

	// 射击：造成伤害
	if (hand[idx].type == CARD_ATTACK) {
		int damage = 12;
		damage -= player.damageLayer;
		if (damage < 0) damage = 0;
		if (player.burstBuff) {
			damage *= 2;
			player.burstBuff = false; // 消耗buff
		}
		CreateBullet(90, 150, damage, BULLET_PLAYER);
	}

	// 防御牌
	if (hand[idx].type == CARD_DEFENSE) {
		PlayerAddShield(10);
	}

	// 爆发牌
	if (hand[idx].type == CARD_BURST) {
		player.burstBuff = true;
	}

	// 干扰牌
	if (hand[idx].type == CARD_DISTURB) {
		enemy2.enemyAttackHalf = true;
	}

	// 弃牌
	discard[discardCount++] = hand[idx];
	for (int j = idx; j < handCount - 1; j++)
		hand[j] = hand[j + 1];

	handCount--;
}

// 卡牌伤害
void CardAttack(int dmg) {
	if (currentLevel == 1 && enemy.isAlive)
	{
		if (!enemy.isAlive) return;

		if (enemy.shield > 0) {
			if (enemy.shield >= dmg) {
				enemy.shield -= dmg;
			}
			else {
				dmg -= enemy.shield;
				enemy.shield = 0;
				enemy.hp -= dmg;
			}
		}
		else {
			enemy.hp -= dmg;
		}

		if (enemy.hp < 0) enemy.hp = 0;
	}
	else if (currentLevel == 2 && enemy2.isAlive)
	{
		if (!enemy2.isAlive) return;

		if (enemy2.shield > 0) {
			if (enemy2.shield >= dmg) {
				enemy2.shield -= dmg;
			}
			else {
				dmg -= enemy2.shield;
				enemy2.shield = 0;
				enemy2.hp -= dmg;
			}
		}
		else {
			enemy2.hp -= dmg;
		}

		if (enemy.hp < 0) enemy.hp = 0;
	}
}

void EndTurnDiscardAll() {
	for (int i = 0; i < handCount; i++) {
		discard[discardCount++] = hand[i];
	}
	handCount = 0;

	if(currentLevel == 1){
		ClearEnemyShield();
		ExecuteEnemyIntent(); // 敌人攻击
		NextEnemyIntent();
	}
	else if(currentLevel == 2) {
		ExecuteEnemy2Intent(); // 敌人攻击
		NextEnemy2Intent();
	}

	Draw5Cards();
}