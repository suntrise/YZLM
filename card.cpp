#include "card.h"
#include "player.h"
#include <graphics.h>
#include <stdio.h>

void LoadCardPic(Card* card, const char* path) {
	loadimage(&card->pic, path, 120, 80);
}

void DrawCard(Card card) { //卡牌外观
	setfillcolor(card.color);
	solidroundrect(card.x, card.y, card.x + card.w, card.y + card.h, 8, 8);
	setlinecolor(WHITE);
	rectangle(card.x, card.y, card.x + card.w, card.y + card.h);

	setfillcolor(RGB(0, 100, 255));
	solidcircle(card.x + 25, card.y + 25, 18);

	setfont(24, 0, _T("微软雅黑"));
	setcolor(WHITE);
	char cost[4];
	sprintf_s(cost, "%d", card.cost);
	outtextxy(card.x + 18, card.y + 13, cost);

	setfont(24, 0, _T("微软雅黑"));
	setcolor(WHITE);
	outtextxy(card.x + 55, card.y + 10, card.name);

    setfont(16, 0, _T("微软雅黑"));
    setcolor(WHITE);
    setbkmode(TRANSPARENT);

	int imgX = card.x + card.w / 2 - 60;
	int imgY = card.y + 50;

	//卡图
	putimage(imgX, imgY, &card.pic);

    // 卡牌描述文本
    char desc[128];
    if (card.type == CARD_ATTACK)
    {
        int dmg = 12 - player.damageLayer;
        if (dmg < 0) dmg = 0;
        sprintf_s(desc, "造成 %d 点伤害", dmg);
        // 爆发提示
        if (player.burstBuff)
            strcat_s(desc, "（x2）");
    }
    else if (card.type == CARD_DEFENSE)
    {
        sprintf_s(desc, "获得10点护盾");
    }
    else if (card.type == CARD_BURST) sprintf_s(desc, "下一张攻击牌双倍伤害");

	else if (card.type == CARD_DISTURB) sprintf_s(desc, "本回合敌人伤害减半");

	setfont(22, 0, _T("微软雅黑"));
	setcolor(WHITE);
	RECT r = {
		card.x + 10,
		card.y + 150,
		card.x + card.w - 10,
		card.y + card.h - 10
	};
	drawtext(desc, &r, DT_LEFT | DT_WORDBREAK);
}

bool IsMouseInCard(Card c, MOUSEMSG m) {
	return m.x >= c.x && m.x <= c.x + c.w
		&& m.y >= c.y && m.y <= c.y + c.h;
}