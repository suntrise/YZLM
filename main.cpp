#include <graphics.h>
#include <conio.h>
#include <mmsystem.h>
#pragma comment(lib,"winmm.lib")

#include "round1.h"
#include "round2.h"

#define WINDOW_WIDTH 1280
#define WINDOW_HEIGHT 720

int currentLevel = 0; // 初始化当前关卡

IMAGE img_bk;
IMAGE img_ship;
IMAGE img_power;

typedef struct { int x, y, w, h; } Button;
Button btnStart = { 540, 280, 200, 70 };
Button btnRound1 = { 540, 400, 160, 70 };

bool CheckBtnClick(Button b, MOUSEMSG m) {
    return m.uMsg == WM_LBUTTONDOWN &&
        m.x >= b.x && m.x <= b.x + b.w &&
        m.y >= b.y && m.y <= b.y + b.h;
}

void DrawStartMenu() {
    putimage(0, 0, &img_bk);
    setbkmode(TRANSPARENT);
    setcolor(WHITE);
    setfont(60, 0, _T("微软雅黑"));
    outtextxy(380, 150, _T("宇宙冷漠 Demo By STR"));

    setfillcolor(RGB(80, 80, 120));
    setcolor(WHITE);
    solidroundrect(btnStart.x, btnStart.y, btnStart.x + btnStart.w, btnStart.y + btnStart.h, 15, 15);
    setfont(36, 0, _T("微软雅黑"));
    outtextxy(btnStart.x + 42, btnStart.y + 15, _T("开始游戏"));

    outtextxy(440, 400, _T("在这冷漠的宇宙里，不断探索……"));
    setfont(30, 0, _T("微软雅黑"));
    outtextxy(1000, 640, _T("作者：SUNTRISE"));
    outtextxy(1000, 680, _T("B站：可执行字符串STR_exe"));

}

void DrawRound0UI() {
    putimage(0, 0, &img_bk);
    setbkmode(TRANSPARENT);
    setcolor(WHITE);
    setfont(30, 0, _T("微软雅黑"));
    outtextxy(200, 200, _T("未来的某一天，你所在的母星深陷星际战争的泥潭中。"));
    outtextxy(200, 250, _T("你是一个宇宙员，为躲避战乱，你驾驶着一艘宇宙飞船，踏上了通往宇宙深处的旅程。"));
    outtextxy(200, 300, _T("不幸的是，敌人已经发现了你，你必须战斗……"));

    // 继续按钮
    setfillcolor(RGB(80, 180, 80));
    setcolor(WHITE);
    solidroundrect(btnRound1.x, btnRound1.y, btnRound1.x + btnRound1.w, btnRound1.y + btnRound1.h, 15, 15);
    setfont(32, 0, _T("微软雅黑"));
    outtextxy(btnRound1.x + 30, btnRound1.y + 15, _T("开始战斗"));
}


int main() {
    initgraph(WINDOW_WIDTH, WINDOW_HEIGHT);
    loadimage(&img_bk, _T(".\\src\\background.jpg"), WINDOW_WIDTH, WINDOW_HEIGHT);
    loadimage(&img_power, _T(".\\src\\power.png"), 80, 80);
    mciSendString(_T("open .\\src\\YZLM.mp3 alias bkmusic"), NULL, 0, NULL);
    mciSendString(_T("play bkmusic repeat"), NULL, 0, NULL);

    // 开始界面
    while (true) {
        BeginBatchDraw();
        DrawStartMenu();
        EndBatchDraw();

        bool gotoRound0 = false;
        while (MouseHit()) {
            MOUSEMSG m = GetMouseMsg();
            if (CheckBtnClick(btnStart, m)) {
                gotoRound0 = true;
                break;
            }
        }
        if (!gotoRound0) {
            Sleep(15);
            continue;
        }

        while (true) {
            BeginBatchDraw();
            DrawRound0UI();
            EndBatchDraw();

            bool enterRound1 = false;
            while (MouseHit())
            {
                MOUSEMSG m = GetMouseMsg();
                if (CheckBtnClick(btnRound1, m)) {
                    enterRound1 = true;
                    RunRound1();
                    break;
                }
            }
            if (enterRound1) break;
            Sleep(15);
        }
    }
    closegraph();
    return 0;
}