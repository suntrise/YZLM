#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include "deck.h"
#include "card.h"
#include "player.h"
#include "enemy.h"
#include "bullet.h"
#include "round2.h"

extern IMAGE img_bk;
extern IMAGE img_ship;
extern IMAGE img_power;

typedef struct { int x, y, w, h; } Button;
static Button btnEnd = { 1140, 520, 120, 50 }; // 回合结束按钮
static Button btnNextLevel = { 540, 500, 200, 70 }; // 下一关按钮
static Button btnBackMenu = { 540, 350, 180, 70 }; // 返回主菜单按钮

void DrawWinUI() {
    putimage(0, 0, &img_bk);
    setbkmode(TRANSPARENT);
    setcolor(WHITE);
    setfont(60, 0, _T("微软雅黑"));
    outtextxy(400, 100, _T("第一关胜利！"));

    setfont(30, 0, _T("微软雅黑"));
    outtextxy(200, 250, _T("你打败了路上遇到的第一个敌人，并获得了奖励："));
    outtextxy(250, 300, _T("爆发：本回合内，下一张打出的攻击牌效果翻倍"));
    outtextxy(250, 350, _T("干扰：本回合内敌人造成的伤害减半"));

    // 下一关按钮
    setfillcolor(RGB(80, 180, 80));
    setcolor(WHITE);
    solidroundrect(btnNextLevel.x, btnNextLevel.y, btnNextLevel.x + btnNextLevel.w, btnNextLevel.y + btnNextLevel.h, 15, 15);
    setfont(32, 0, _T("微软雅黑"));
    outtextxy(btnNextLevel.x + 30, btnNextLevel.y + 15, _T("下一关"));
}

void DrawLoseUI() {
    putimage(0, 0, &img_bk);
    setbkmode(TRANSPARENT);
    setcolor(WHITE);
    setfont(60, 0, _T("微软雅黑"));
    outtextxy(300, 200, _T("你的宇宙探索之旅，结束了……"));

    // 返回主菜单按钮
    setfillcolor(RGB(80, 180, 80));
    setcolor(WHITE);
    solidroundrect(btnBackMenu.x, btnBackMenu.y, btnBackMenu.x + btnBackMenu.w, btnBackMenu.y + btnBackMenu.h, 15, 15);
    setfont(32, 0, _T("微软雅黑"));
    outtextxy(btnBackMenu.x + 30, btnBackMenu.y + 15, _T("返回主菜单"));
}

static void DrawGameUI() {
    putimage(0, 0, &img_bk);
    putimage(80, 80, &img_ship);

    DrawPlayerUI();
    setbkmode(TRANSPARENT);
    putimage(10, 500, &img_power);
    setcolor(WHITE);
    setfont(30, 0, _T("微软雅黑"));
    outtextxy(20, 10, _T("第一关"));

    char num[10];
    setfont(40, 0, _T("微软雅黑"));
    sprintf_s(num, "%d", player.curPower);
    outtextxy(40, 520, num);
    DrawDeckUI(10, 600);
    DrawDiscardUI(1200, 600);
    DrawHand();
    DrawEnemyUI();
    DrawEnemyIntent();
    setfillcolor(RGB(80,80,200));
    solidroundrect(btnEnd.x, btnEnd.y, btnEnd.x + btnEnd.w, btnEnd.y + btnEnd.h, 10, 10);
    setfont(30, 0, _T("微软雅黑"));
    outtextxy(btnEnd.x + 15, btnEnd.y + 10, _T("回合结束"));
    UpdateDrawBullet();
}

static bool InBtn(Button b, MOUSEMSG m){
 return m.x>=b.x&&m.x<=b.x+b.w&&m.y>=b.y&&m.y<=b.y+b.h;
}

static void StartDrag(MOUSEMSG m){
    for (int i = 0;i < handCount;i++) {
        if (IsMouseInCard(hand[i], m)) { 
            isDragging = true; 
            dragIndex = i; 
            return; 
        }
    }
}

static void DragMove(int mx,int my){
    if(!isDragging||dragIndex<0) return;
    hand[dragIndex].x=mx-hand[dragIndex].w/2;
    hand[dragIndex].y=my-hand[dragIndex].h/2;
}

static void EndDrag(int mx,int my){
    if(!isDragging || dragIndex < 0){ 
        isDragging=false; 
        dragIndex=-1; 
        return; 
 }
    if(my < 400) {
        PlaySelectedCardByIndex(dragIndex);
    }
        isDragging = false;
        dragIndex = -1;
}

void RunRound1(){
    currentLevel = 1;
    InitBulletAll();
    InitPlayer(); 
    InitDeck();
    InitEnemy();
    Draw5Cards();

    while(1){
      BeginBatchDraw(); 
      DrawGameUI(); 
      EndBatchDraw();

      if(player.hp <= 0){ 
          Sleep(500);
          while (true) {
              BeginBatchDraw();
              DrawLoseUI();
              EndBatchDraw();

              while (MouseHit()) {
                  MOUSEMSG m = GetMouseMsg();
                  if (m.uMsg == WM_LBUTTONDOWN && InBtn(btnBackMenu, m)) {
                      return;
                  }
              }
          }
      }
      if(!enemy.isAlive || enemy.hp <= 0){
          Sleep(500);
          // 第一关结束后显示胜利界面
          while (true) {
              BeginBatchDraw();
              DrawWinUI();
              EndBatchDraw();

              while (MouseHit()) {
                  MOUSEMSG m = GetMouseMsg();
                  if (m.uMsg == WM_LBUTTONDOWN && InBtn(btnNextLevel, m)) {
                      RunRound2();
                      closegraph();
                  }
              }
              Sleep(15);
          }
          break; 
      }
      while(MouseHit()){
        MOUSEMSG m=GetMouseMsg();
        if(m.uMsg==WM_LBUTTONDOWN){ 
            StartDrag(m); 
            if(InBtn(btnEnd,m)) {
                EndTurnDiscardAll();
            }
        }
        if(m.uMsg==WM_MOUSEMOVE) DragMove(m.x,m.y);
        if(m.uMsg==WM_LBUTTONUP) EndDrag(m.x,m.y);
      }
      Sleep(15);
    }
}
