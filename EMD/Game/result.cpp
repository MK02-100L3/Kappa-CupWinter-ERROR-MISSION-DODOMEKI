#include "stdafx.h"
#include "result.h"
#include "Title.h"

void result::Initialize(
    bool clear,
    float time,
    int score,
    int whiteCount,
    int helCount)
{
    isClear = clear;

    gameTime = time;
    totalScore = score;

    whiteCellKills = whiteCount;
    helTKills = helCount;
}

bool result::Start()
{
    ResultText.SetPosition({ 0.0f, 400.0f, 0.0f });
    ResultText.SetColor(g_vec4Yellow);

    Timer.SetPosition({ 0.0f, 200.0f, 0.0f });
    Timer.SetColor(g_vec4White);

    Kill1.SetPosition({ 0.0f, 100.0f, 0.0f });
    Kill1.SetColor(g_vec4White);

    Kill2.SetPosition({ 0.0f, 0.0f, 0.0f });
    Kill2.SetColor(g_vec4White);

    Score.SetPosition({ 0.0f, -150.0f, 0.0f });
    Score.SetColor(g_vec4Yellow);

    ReturnText.SetPosition({ 0.0f, -350.0f, 0.0f });
    ReturnText.SetColor(g_vec4White);
    ReturnText.SetText(L"B : TITLE");

    return true;
}

void result::Update()
{
    if (g_pad[0]->IsTrigger(enButtonB))
    {
        NewGO<Title>(0);

        DeleteGO(this);
        return;
    }
}

void result::Render(RenderContext& rc)
{
    wchar_t text[128];

    if (isClear)
    {
        ResultText.SetText(L"GAME CLEAR");
    }
    else
    {
        ResultText.SetText(L"GAME OVER");
    }

    ResultText.Draw(rc);

    swprintf_s(text, L"TIME : %.1f", gameTime);
    Timer.SetText(text);
    Timer.Draw(rc);

    swprintf_s(text, L"WHITE CELL : %d", whiteCellKills);
    Kill1.SetText(text);
    Kill1.Draw(rc);

    swprintf_s(text, L"HEL-T : %d", helTKills);
    Kill2.SetText(text);
    Kill2.Draw(rc);

    swprintf_s(text, L"SCORE : %d", totalScore);
    Score.SetText(text);
    Score.Draw(rc);

    ReturnText.Draw(rc);
}