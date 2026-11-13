#include"DxLib.h"
#include <stdio.h>
#include <string.h>



int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPSTR lpCmdLine,
    int nCmdShow)
{
    ChangeWindowMode(TRUE);
    SetGraphMode(800, 450, 32);


    if (DxLib_Init() == -1)
    {
        return -1;
    }


    SetDrawScreen(DX_SCREEN_BACK);


    int blue = GetColor(0, 120, 230);
    int white = GetColor(255, 255, 255);
    int red = GetColor(240, 30, 60);
    int black = GetColor(30, 50, 80);
    int lightBlue = GetColor(230, 245, 255);
    int pink = GetColor(255, 240, 242);
    int gray = GetColor(190, 210, 230);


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


        int click =
            (mouse & MOUSE_INPUT_LEFT) &&
            !(oldMouse & MOUSE_INPUT_LEFT);


        ClearDrawScreen();


        DrawBox(0, 0, 800, 450, lightBlue, TRUE);


        DrawString(15, 10,
            "フィッシング詐欺検出システム",
            black);
        DrawBox(65, 45, 735, 425, white, TRUE);
        DrawString(100, 65, "判定結果", black);


        DrawBox(100, 95, 700, 215, red, FALSE);
        DrawBox(101, 96, 699, 214, pink, TRUE);




        DrawCircle(175, 155, 38, red, FALSE);


        if (showResult == 1)
        {
            DrawFormatString(148, 153, red,
                "%d%%", risk);
        }
        else
        {
            DrawString(150, 153, "_ _%", red);
        }


        SetFontSize(36);


        if (showResult == 1)
        {
            if (risk >= 81)
                DrawString(230, 145, "★★★★★", red);
            else if (risk >= 61)
                DrawString(230, 145, "★★★★☆", red);
            else if (risk >= 41)
                DrawString(230, 145, "★★★☆☆", red);
            else if (risk >= 21)
                DrawString(230, 145, "★★☆☆☆", red);
            else
                DrawString(230, 145, "★☆☆☆☆", red);
        }
        else
        {
            DrawString(260, 170, "☆☆☆☆☆", red);
        }


        SetFontSize(16);


        DrawString(100, 230,
            "メールアドレス", black);


        DrawBox(100, 255, 700, 290,
            gray, FALSE);
        DrawBox(101, 256, 699, 289,
            white, TRUE);


        DrawKeyInputString(110, 265, emailInput);






        DrawKeyInputString(110, 340, riskInput);


        DrawBox(300, 330, 470, 370,
            blue, TRUE);
        DrawString(340, 342,
            "結果を表示", white);


        DrawBox(490, 330, 690, 370,
            blue, TRUE);
        DrawString(515, 342,
            "入力画面へ戻る", white);


        if (click)
        {
            if (mouseX >= 100 && mouseX <= 700 &&
                mouseY >= 255 && mouseY <= 290)
            {
                SetActiveKeyInput(emailInput);
            }


            else if (mouseX >= 100 && mouseX <= 269 &&
                mouseY >= 330 && mouseY <= 365)


            {
                SetActiveKeyInput(riskInput);
            }


            else if (mouseX >= 300 && mouseX <= 470 &&
                mouseY >= 330 && mouseY <= 370)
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


            else if (mouseX >= 490 && mouseX <= 690 &&
                mouseY >= 330 && mouseY <= 370)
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