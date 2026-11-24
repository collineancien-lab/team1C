#include "DxLib.h"
#include <stdio.h>
#include <string.h>

const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 450;

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    ChangeWindowMode(TRUE); //ウィンドウモードで起動
    SetGraphMode(800, 450, 32);

    if (DxLib_Init() == -1) //ＤＸライブラリ初期化処理
    {
        return -1;
    }

    SetDrawScreen(DX_SCREEN_BACK);

    SetMainWindowText("フィッシング詐欺判定システム");

    //フォント
    int fontTitle = CreateFontToHandle("メイリオ", 26, 8, DX_FONTTYPE_ANTIALIASING);
    int fontTitleB = CreateFontToHandle("メイリオ", 35, 10, DX_FONTTYPE_ANTIALIASING);
    int fontSub = CreateFontToHandle("メイリオ", 15, 2, DX_FONTTYPE_ANTIALIASING);
    int fontLabel = CreateFontToHandle("メイリオ", 14, 2, DX_FONTTYPE_ANTIALIASING);
    int fontSmall = CreateFontToHandle("メイリオ", 12, 1, DX_FONTTYPE_ANTIALIASING);
    int fontPct = CreateFontToHandle("メイリオ", 22, 6, DX_FONTTYPE_ANTIALIASING); //円の中の%用

    //色の定義
    int blue = GetColor(0, 122, 240);
    int white = GetColor(255, 255, 255);
    int red = GetColor(240, 30, 60);
    int orange = GetColor(255, 140, 0);
    int black = GetColor(30, 50, 80);
    int lightBlue = GetColor(225, 243, 255);
    int pink = GetColor(255, 240, 242);
    int gray = GetColor(190, 210, 230);

    int green = GetColor(0, 128, 0);
    int green2 = GetColor(128, 192, 128);

    //ロボ画像
    int roboHandle = LoadGraph("robo.png");

    //白いリング画像をメモリ上に作成
    //作りたい外半径×２＋余白
    int ringSize = 80;
    //画僧の幅、高さ
    int ringGraph = MakeScreen(ringSize, ringSize, TRUE);
    SetDrawScreen(ringGraph);
    ClearDrawScreen();       //画面クリア                   //TRUE：塗りつぶす　
    //円の描写（円の中心のｘ、　ｙ、　半径、色、　　　　　　　FALSE：輪郭のみ、戻り値）
 //中心座標ringSize / 2.0f　　　　　　半径：作りたい外半径ー（線の太さ / 2.0f）
    DrawCircleAA(40.0f, 40.0f, 34.0f, 64, GetColor(255, 255, 255), FALSE, 8.0f);
    SetDrawScreen(DX_SCREEN_BACK); // 描画先を裏画面に戻す

    //キー入力
    int emailInput = MakeKeyInput(255, TRUE, FALSE, FALSE);
    int riskInput = MakeKeyInput(3, TRUE, FALSE, TRUE);

    char email[256] = "";
    char riskText[4] = "";



    SetActiveKeyInput(emailInput);
    int oldMouse = 0;

    while (ProcessMessage() == 0)
    {
        int mouse = GetMouseInput();
        int mouseX, mouseY;
        GetMousePoint(&mouseX, &mouseY);
        int click = (mouse & MOUSE_INPUT_LEFT) && !(oldMouse & MOUSE_INPUT_LEFT);

        ClearDrawScreen();

        //背景
        DrawBox(0, 0, 800, 450, lightBlue, TRUE);

        //白カード
        int cardWidth = 560;
        int cardHeight = 370;

        int cardX1 = (800 - cardWidth) / 2;
        int cardY1 = (450 - cardHeight) / 2;

        int cardX2 = cardX1 + cardWidth;
        int cardY2 = cardY1 + cardHeight;

        //角が丸い□
        DrawRoundRect(cardX1, cardY1, cardX2, cardY2, 12, 12, white, TRUE);


        DrawStringToHandle(340, 65, "判定結果", black, fontTitleB);

        //仮
        int showResult = 1;
        int risk = 40;


        //％が81％以上ならピンク、それ以外は水色
        int boxBgColor = (showResult == 1 && risk >= 81) ? pink : lightBlue; //枠内
        int boxBorderColor = (showResult == 1 && risk >= 81) ? red : blue;    //枠

        DrawBox(150, 110, 650, 215, boxBgColor, TRUE);
        DrawBox(151, 110, 649, 215, boxBorderColor, FALSE);
        DrawBox(152, 111, 648, 214, boxBorderColor, FALSE);
        DrawBox(153, 112, 647, 213, boxBorderColor, FALSE);



        //危険度円座標中心（cx,cy）
        int cx = 230;
        int cy = 163;

        //欠けている部分の描写（灰色）
        SetDrawBright(200, 215, 230);
        //cx - ringSize / 2, cy - ringSize / 2

        DrawGraph(cx - 40, cy - 40, ringGraph, TRUE);

        //％のゲージ色変え
        int gaugeColor = blue;
        if (risk >= 61)
        {
            SetDrawBright(240, 30, 60); //赤
            gaugeColor = red;
        }
        else if (risk >= 21)
        {
            SetDrawBright(255, 140, 0); //オレンジ
            gaugeColor = orange;
        }
        else
        {
            SetDrawBright(0, 122, 240); //青
            gaugeColor = blue;
        }

        //%ごとにリングを描画
        if (risk > 0)
        {
            DrawCircleGauge(cx, cy, (double)risk, ringGraph, 0.0);
        }


        SetDrawBright(255, 255, 255);

        //円の中央に「〇〇%」を表示
        char pctStr[4];
        sprintf_s(pctStr, sizeof(pctStr), "%d%%", risk);
        int strWidth = GetDrawStringWidthToHandle(pctStr, (int)strlen(pctStr), fontPct);
        DrawStringToHandle(cx - strWidth / 2, cy - 11, pctStr, gaugeColor, fontPct);


        //判定テキストと星の表示
        if (showResult == 1)
        {
            if (risk >= 81)
            {
                DrawStringToHandle(320, 135, "危険度：極めて高い", black, fontTitle);
                DrawStringToHandle(315, 167, "★★★★★", red, fontTitleB);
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
                DrawStringToHandle(320, 135, "危険度：極めて低い", black, fontTitle);
                DrawStringToHandle(315, 167, "★☆☆☆☆", blue, fontTitleB);
            }
        }

        //ロボ画像
        DrawExtendGraph(535, 120, 610, 205, roboHandle, TRUE);

        //入力されたメールアドレスの表示
        DrawStringToHandle(150, 230, "判定したメールアドレス", black, fontSub);

        DrawBox(150, 255, 649, 290, white, TRUE);
        DrawBox(150, 255, 649, 290, gray, FALSE);


        SetFontSize(23);
        DrawKeyInputString(104, 260, emailInput);
        DrawKeyInputString(110, 336, riskInput);

        //下のボタン
        DrawBox(300, 330, 470, 370, blue, TRUE);
        DrawStringToHandle(340, 342, "結果を表示", white, fontSub);

        DrawBox(490, 330, 660, 370, blue, TRUE);
        DrawStringToHandle(515, 342, "入力画面へ戻る", white, fontSub);

        //画面のクリック処理
        if (click)
        {
            if (mouseX >= 100 && mouseX <= 700 && mouseY >= 255 && mouseY <= 290)
            {
                SetActiveKeyInput(emailInput);
            }
            else if (mouseX >= 100 && mouseX <= 269 && mouseY >= 330 && mouseY <= 365)
            {
                SetActiveKeyInput(riskInput);
            }
            else if (mouseX >= 300 && mouseX <= 470 && mouseY >= 330 && mouseY <= 370)
            {
                SetActiveKeyInput(-1);

                GetKeyInputString(email, emailInput);
                GetKeyInputString(riskText, riskInput);

                risk = atoi(riskText);
                if (risk < 0)   risk = 0;
                if (risk > 100) risk = 100;

                showResult = 1;
            }
            else if (mouseX >= 490 && mouseX <= 660 && mouseY >= 330 && mouseY <= 370)
            {
                SetActiveKeyInput(-1);

                SetKeyInputString("", emailInput);
                SetKeyInputString("", riskInput);

                email[0] = '\0';
                riskText[0] = '\0';

                risk = 0;
                showResult = 0;

                SetActiveKeyInput(emailInput);
            }
        }

        ScreenFlip();
        oldMouse = mouse;
    }

    DeleteGraph(roboHandle);
    DxLib_End();
    return 0;
}


