#include"DxLib.h"
#include <stdio.h>
#include <string.h>


int WINAPI WinMain(HINSTANCE hInstance,HINSTANCE hPrevInstance,LPSTR lpCmdLine,int nCmdShow)
{
    ChangeWindowMode(TRUE); // ウィンドウモードで起動
    SetGraphMode(800, 450, 32);


    if (DxLib_Init() == -1) // ＤＸライブラリ初期化処理
    {
        return -1;
    }


    SetDrawScreen(DX_SCREEN_BACK);

    //色の定義
    int blue = GetColor(0, 122, 240);
    int white = GetColor(255, 255, 255);
    int red = GetColor(240, 30, 60);
    int black = GetColor(30, 50, 80);
    int lightBlue = GetColor(230, 245, 255);
    int pink = GetColor(255, 240, 242);
    int gray = GetColor(190, 210, 230);
 
    int green = GetColor(0, 128, 0);
    int green2 = GetColor(128, 192, 128);


    int emailInput = MakeKeyInput(255, TRUE, FALSE, FALSE);
    int riskInput = MakeKeyInput(3, TRUE, FALSE, TRUE);


    char email[256] = "";
    char riskText[4] = "";


    int risk = 0;
    int showResult = 0;


    SetActiveKeyInput(emailInput);


    int oldMouse = 0;

    while (ProcessMessage() == 0)
    {
        int mouse = GetMouseInput();
        int mouseX, mouseY;

        GetMousePoint(&mouseX, &mouseY);

        int click =(mouse & MOUSE_INPUT_LEFT)&&!(oldMouse & MOUSE_INPUT_LEFT);


        ClearDrawScreen();


        DrawBox(0, 0, 800, 450, lightBlue, TRUE);


        DrawString(15, 10,"フィッシング詐欺検出システム",black);
        DrawBox(65, 45, 735, 425, white, TRUE);
        SetFontSize(26);
        DrawString(100, 65, "判定結果", black);

        SetFontSize(16);

        DrawBox(101, 96, 699, 214, lightBlue, TRUE);
        //枠＋太さ調節
        DrawBox(100, 95, 700, 215, blue, FALSE);
        DrawBox(101, 96, 699, 214, blue, FALSE);
        DrawBox(102, 97, 698, 213, blue, FALSE);

    
        //危険度の円
        DrawCircle(175, 155, 38, red, FALSE);
        DrawCircleGauge(175, 155, 38, risk / 100.0, GetColor(255, 50, 80));


        if (showResult == 1)
        {
            DrawFormatString(148, 153, red,"%d%%", risk);
        }
      
            if (risk >= 81)
            {
                DrawBox(101, 96, 699, 214, pink, TRUE);
                //枠＋太さ調節
                DrawBox(100, 95, 700, 215, red, FALSE);
                DrawBox(101, 96, 699, 214, red, FALSE);
                DrawBox(102, 97, 698, 213, red, FALSE);

                SetFontSize(34);
                DrawString(230, 110, "危険度：極めて高い", black);
                DrawString(225, 145, "★★★★★", red);
            }
            else if (risk >= 61)
            {
                SetFontSize(34);
                DrawString(230, 110, "危険度：高い", black);
                DrawString(230, 145, "★★★★☆", red);
            }
            else if (risk >= 41)
            {
                SetFontSize(34);
                DrawString(230, 100, "危険度：普通", black);
                DrawString(230, 145, "★★★☆☆", red);
            }
            else if (risk >= 21)
            {
                SetFontSize(34);
                DrawString(230, 100, "危険度：低い", black);
                DrawString(230, 145, "★★☆☆☆", red);
            }
            else
            {
                SetFontSize(34);
                DrawString(150, 140, "10%", blue);
                DrawString(230, 110, "危険度：極めて低い", black);
                DrawString(230, 155, "★☆☆☆☆", blue);
            }
     
        SetFontSize(16);

        DrawString(100, 230,"判定したメールアドレス", black);


        DrawBox(100, 255, 700, 290,gray, FALSE);
        DrawBox(101, 256, 699, 289,white, TRUE);


        DrawKeyInputString(110, 265, emailInput);


        DrawKeyInputString(110, 340, riskInput);


        DrawBox(300, 330, 470, 370,blue, TRUE);
        DrawString(340, 342,"結果を表示", white);


        DrawBox(490, 330, 690, 370,blue, TRUE);
        DrawString(515, 342,"入力画面へ戻る", white);


        if (click)
        {
            if (mouseX >= 100 && mouseX <= 700 &&mouseY >= 255 && mouseY <= 290)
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


                if (risk < 0)
                    risk = 0;


                if (risk > 100)
                    risk = 100;


                showResult = 1;
            }


            else if (mouseX >= 490 && mouseX <= 690 && mouseY >= 330 && mouseY <= 370)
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
}