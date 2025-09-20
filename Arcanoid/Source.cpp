#include "windows.h"
#include <iostream>
using namespace std;

typedef struct {
    float x, y, dx, dy, width, height, speed;
    HBITMAP hBitmap;
} sprite;

sprite racket;
sprite ball;
sprite cube;

bool game = false;

struct {
    HWND hWnd;
    HDC device_context, context;
    int width, height;
} window;

HBITMAP hBack;

void Game() {
    racket.hBitmap = (HBITMAP)LoadImageA(NULL, "racket.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
    ball.hBitmap = (HBITMAP)LoadImageA(NULL, "ball.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
    cube.hBitmap = (HBITMAP)LoadImageA(NULL, "cube.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
    hBack = (HBITMAP)LoadImageA(NULL, "back.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);

    racket.x = window.width / 2;
    racket.y = window.height - racket.height;
    racket.width = 200;
    racket.height = 50;
    racket.speed = 40;

    ball.x = racket.x;
    ball.y = racket.y - ball.height;
    ball.dx = (rand() % 121 + 29) / 100;
    ball.dy = -(2 - ball.dx);
    ball.width = 20;
    ball.height = 20;
    ball.speed = 15;

    cube.x = racket.x;
    cube.y = 0;
    cube.width = 20;
    cube.height = 20;
}

void Sound() {

}

void Process()
{
    if (GetAsyncKeyState(VK_LEFT)) racket.x -= racket.speed;
    if (GetAsyncKeyState(VK_RIGHT)) racket.x += racket.speed;

    if (!game && GetAsyncKeyState(VK_SPACE))
    {
        game = true;
    }
}

void ShowBitmap(HDC hDC, int x, int y, int x1, int y1, HBITMAP hBitmapBall, bool alpha = false)
{
    HBITMAP hbm, hOldbm;
    HDC hMemDC;
    BITMAP bm;

    hMemDC = CreateCompatibleDC(hDC);
    hOldbm = (HBITMAP)SelectObject(hMemDC, hBitmapBall);

    if (hOldbm)
    {
        GetObject(hBitmapBall, sizeof(BITMAP), (LPSTR)&bm);

        if (alpha)
        {
            TransparentBlt(window.context, x, y, x1, y1, hMemDC, 0, 0, x1, y1, RGB(0, 0, 0));
        }
        else
        {
            StretchBlt(hDC, x, y, x1, y1, hMemDC, 0, 0, bm.bmWidth, bm.bmHeight, SRCCOPY);
        }

        SelectObject(hMemDC, hOldbm);
    }

    DeleteDC(hMemDC);
}

void ShowBitmap() {
    ShowBitmap(window.context, 0, 0, window.width, window.height, hBack);
    ShowBitmap(window.context, racket.x, racket.y, racket.width, racket.height, racket.hBitmap);
    ShowBitmap(window.context, ball.x, ball.y, ball.width, ball.height, ball.hBitmap, true);
    ShowBitmap(window.context, cube.x, cube.y, cube.width, cube.height, cube.hBitmap);
}

void LimitRacket()
{
    racket.x = max(racket.x, racket.width / 2.);
    racket.x = min(racket.x, window.width - racket.width / 2.);
}

void CheckWalls()
{
    if (ball.x < ball.width || ball.x > window.width - ball.width)
    {
        ball.dx *= -1;
    }
}

void CheckRoof()
{
    if (ball.y < ball.height + racket.height)
    {
        ball.dy *= -1;
    }
}

bool tail = false;

void CheckFloor()
{
    if (ball.y > window.height - ball.height - racket.height)
    {
        if (!tail && ball.x >= racket.x - racket.width / 2. - ball.width && ball.x <= racket.x + racket.width / 2. + ball.width)
        {
            ball.dy *= -1;
        }
        else
        {
            tail = true;
            if (ball.y - ball.height > window.height)
            {
                ball.dy = (rand() % 121 + 29) / 100;
                ball.dx = -(1 - ball.dy);
                ball.x = racket.x;
                ball.y = racket.y - ball.height;
                game = false;
                tail = false;
            }
        }
    }
}

void ProcessRoom()
{
    CheckWalls();
    CheckRoof();
    CheckFloor();
}

void ProcessBall()
{
    if (game)
    {
        ball.x += ball.dx * ball.speed;
        ball.y += ball.dy * ball.speed;
    }
    else
    {
        ball.x = racket.x;
    }
}

void InitWindow()
{
    SetProcessDPIAware();
    window.hWnd = CreateWindow(0, 0, WS_POPUP | WS_VISIBLE | WS_MAXIMIZE, 0, 0, 0, 0, 0, 0, 0, 0);

    RECT r;
    GetClientRect(window.hWnd, &r);
    window.device_context = GetDC(window.hWnd);
    window.width = r.right - r.left;
    window.height = r.bottom - r.top;
    window.context = CreateCompatibleDC(window.device_context);
    SelectObject(window.context, CreateCompatibleBitmap(window.device_context, window.width, window.height));
    GetClientRect(window.hWnd, &r);
}

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR    lpCmdLine,
    _In_ int       nCmdShow)
{
    InitWindow();
    Game();
    while (!GetAsyncKeyState(VK_ESCAPE))
    {
        ShowBitmap();
        BitBlt(window.device_context, 0, 0, window.width, window.height, window.context, 0, 0, SRCCOPY);
        Sleep(16);

        Process();
        LimitRacket();
        ProcessBall();
        ProcessRoom();
    }
}