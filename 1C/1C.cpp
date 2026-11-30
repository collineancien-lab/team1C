/* 画面2枚目 岡本 */

#include "DxLib.h"
#include <stdio.h>
#include <string.h>

const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 450;

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    ChangeWindowMode(TRUE);
    SetGraphMode(WINDOW_WIDTH, WINDOW_HEIGHT, 32);

    if (DxLib_Init() == -1)
    {
        return -1;
    }

    SetDrawScreen(DX_SCREEN_BACK);
    SetMainWindowText("フィッシング詐欺判定システム");

    // フォント
    int fontTitle = CreateFontToHandle("メイリオ", 26, 8, DX_FONTTYPE_ANTIALIASING);
    int fontTitleB = CreateFontToHandle("メイリオ", 35, 10, DX_FONTTYPE_ANTIALIASING);
    int fontSub = CreateFontToHandle("メイリオ", 15, 2, DX_FONTTYPE_ANTIALIASING);
    int fontPct = CreateFontToHandle("メイリオ", 22, 6, DX_FONTTYPE_ANTIALIASING);

    // 色
    int blue = GetColor(0, 122, 240);
    int white = GetColor(255, 255, 255);
    int red = GetColor(240, 30, 60);
    int orange = GetColor(255, 140, 0);
    int black = GetColor(30, 50, 80);
    int lightBlue = GetColor(225, 243, 255);
    int pink = GetColor(255, 240, 242);
    int gray = GetColor(190, 210, 230);

    // 仮の判定結果（画面連携時に置き換える）
    char email[] = "support@example.com";
    int risk = 40;
    int showResult = 1;

    // ロボ画像
    int roboHandle = LoadGraph("robo.png");

    // 背景リング画像を作成
    int ringSize = 80;
    int ringGraph = MakeScreen(ringSize, ringSize, TRUE);

    SetDrawScreen(ringGraph);
    ClearDrawScreen();
    DrawCircleAA(40.0f, 40.0f, 34.0f, 64,
        GetColor(255, 255, 255), FALSE, 8.0f);
    SetDrawScreen(DX_SCREEN_BACK);

    int oldMouse = 0;

    while (ProcessMessage() == 0)
    {
        int mouse = GetMouseInput();
        int click = (mouse & MOUSE_INPUT_LEFT) && !(oldMouse & MOUSE_INPUT_LEFT);

        ClearDrawScreen();

        // 背景とカード
        DrawBox(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, lightBlue, TRUE);
        DrawRoundRect(120, 40, 680, 410, 12, 12, white, TRUE);

        DrawStringToHandle(340, 65, "判定結果", black, fontTitleB);

        // 危険度表示エリア
        int boxBgColor = (showResult && risk >= 81) ? pink : lightBlue;
        int boxBorderColor = (showResult && risk >= 81) ? red : blue;

        DrawBox(150, 110, 650, 215, boxBgColor, TRUE);
        DrawBox(150, 110, 650, 215, boxBorderColor, FALSE);
        DrawBox(151, 111, 649, 214, boxBorderColor, FALSE);
        DrawBox(152, 112, 648, 213, boxBorderColor, FALSE);

        // 危険度の円ゲージ
        int cx = 230;
        int cy = 163;

        SetDrawBright(200, 215, 230);
        DrawGraph(cx - 40, cy - 40, ringGraph, TRUE);

        int gaugeColor;
        if (risk >= 61)
        {
            gaugeColor = red;
            SetDrawBright(240, 30, 60);
        }
        else if (risk >= 21)
        {
            gaugeColor = orange;
            SetDrawBright(255, 140, 0);
        }
        else
        {
            gaugeColor = blue;
            SetDrawBright(0, 122, 240);
        }

        if (risk > 0)
        {
            DrawCircleGauge(cx, cy, (double)risk, ringGraph, 0.0);
        }

        SetDrawBright(255, 255, 255);

        char pctStr[8];
        sprintf_s(pctStr, sizeof(pctStr), "%d%%", risk);
        int strWidth = GetDrawStringWidthToHandle(pctStr, (int)strlen(pctStr), fontPct);
        DrawStringToHandle(cx - strWidth / 2, cy - 11, pctStr, gaugeColor, fontPct);

        // 判定テキストと星
        if (showResult)
        {
            if (risk >= 81)
            {
                DrawStringToHandle(300, 135, "危険度：極めて高い", black, fontTitle);
                DrawStringToHandle(305, 167, "★★★★★", red, fontTitleB);
            }
            else if (risk >= 61)
            {
                DrawStringToHandle(320, 135, "危険度：高い", black, fontTitle);
                DrawStringToHandle(315, 167, "★★★★☆", red, fontTitleB);
            }
            else if (risk >= 41)
            {
                DrawStringToHandle(320, 135, "危険度：普通", black, fontTitle);
                DrawStringToHandle(315, 167, "★★★☆☆", orange, fontTitleB);
            }
            else if (risk >= 21)
            {
                DrawStringToHandle(320, 135, "危険度：低い", black, fontTitle);
                DrawStringToHandle(315, 167, "★★☆☆☆", orange, fontTitleB);
            }
            else
            {
                DrawStringToHandle(300, 135, "危険度：極めて低い", black, fontTitle);
                DrawStringToHandle(305, 167, "★☆☆☆☆", blue, fontTitleB);
            }
        }

        // ロボ画像
        DrawExtendGraph(535, 120, 610, 205, roboHandle, TRUE);

        // 判定したメールアドレス（入力欄ではなく文字表示）
        DrawStringToHandle(150, 230, "判定したメールアドレス", black, fontSub);
        DrawBox(150, 255, 649, 290, white, TRUE);
        DrawBox(150, 255, 649, 290, gray, FALSE);
        DrawStringToHandle(160, 265, email, black, fontSub);

        // ボタン（現時点では画面表示用）
        DrawBox(300, 330, 470, 370, blue, TRUE);
        DrawStringToHandle(350, 342, "結果を表示", white, fontSub);

        DrawBox(490, 330, 660, 370, blue, TRUE);
        DrawStringToHandle(522, 342, "入力画面へ戻る", white, fontSub);

        // 仮のボタン動作
        if (click)
        {
            int mouseX, mouseY;
            GetMousePoint(&mouseX, &mouseY);

            if (mouseX >= 300 && mouseX <= 470 && mouseY >= 330 && mouseY <= 370)
            {
                showResult = 1;
            }
            else if (mouseX >= 490 && mouseX <= 660 && mouseY >= 330 && mouseY <= 370)
            {
                // 入力画面への遷移処理は、画面を接続するときに追加
            }
        }

        ScreenFlip();
        oldMouse = mouse;
    }

    DeleteGraph(ringGraph);
    DeleteGraph(roboHandle);
    DxLib_End();

    return 0;
}