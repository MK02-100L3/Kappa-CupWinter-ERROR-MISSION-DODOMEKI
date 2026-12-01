#include "stdafx.h"
#include "Explanation.h"
#include "GM1.h"
#include "GM2.h"
bool Explanation::Start()
{
    text1.SetPosition({ 0.0f, 400.0f, 0.0f });
    text1.SetText(L"HOW TO PLAY");

    text2.SetPosition({ 0.0f, 200.0f, 0.0f });
    text2.SetText(L"LEFT STICK : MOVE X / Y");

    text3.SetPosition({ 0.0f, 100.0f, 0.0f });
    text3.SetText(L"RIGHT STICK : AIM");

    text4.SetPosition({ 0.0f, 0.0f, 0.0f });
    text4.SetText(L"X / B : MOVE Z    LB / RB : SHOOT");

    startText.SetPosition({ 0.0f, -300.0f, 0.0f });
    startText.SetText(L"Press B");

    text1.SetColor(g_vec4White);
    text2.SetColor(g_vec4White);
    text3.SetColor(g_vec4White);
    text4.SetColor(g_vec4White);
    startText.SetColor(g_vec4Yellow);

    return true;
}

void Explanation::Update()
{
    //// タイトルで押したAを一度離す
    //if (!released)
    //{
    //    if (!g_pad[0]->IsPress(enButtonA))
    //    {
    //        released = true;
    //    }

    //    return;
    //}

    //if (g_pad[0]->IsPress(enButtonA))
    //{
    //    holdTime += g_gameTime->GetFrameDeltaTime();
    //}
    //else
    //{
    //    holdTime = 0.0f;
    //}

    //if (holdTime >= 0.2f)
    //{
    //    NewGO<GM1>(0);

    //    DeleteGO(this);
    //    return;
    //}
    if (g_pad[0]->IsPress(enButtonB))
    {
        NewGO<GM1>(0);

         DeleteGO(this);
         return;
    }
    if (g_pad[0]->IsPress(enButtonX))
    {
        NewGO<GM2>(0);

        DeleteGO(this);
        return;
    }
}

void Explanation::Render(RenderContext& rc)
{
    text1.Draw(rc);
    text2.Draw(rc);
    text3.Draw(rc);
    text4.Draw(rc);
    startText.Draw(rc);
}