#ifndef CARD_H
#define CARD_H

#include <graphics.h>

typedef enum {
    CARD_ATTACK,
    CARD_DEFENSE,
    CARD_BURST,
    CARD_DISTURB
} CardType;

typedef struct {
    int x, y, w, h;
    int cost;
    char name[20];
    char desc[50];
    COLORREF color;
    IMAGE pic;
    bool inHand;
    bool selected;
    CardType type; // 新增卡牌类型

} Card;

void LoadCardPic(Card* card, const char* path);
void DrawCard(Card card);
bool IsMouseInCard(Card c, MOUSEMSG m);

#endif