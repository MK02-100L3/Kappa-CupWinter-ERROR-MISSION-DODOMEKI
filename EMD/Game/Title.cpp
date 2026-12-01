#include "stdafx.h"
#include "Title.h"
#include "Explanation.h"

bool Title::Start()
{
    titleText.SetPosition({ 0.0f, 200.0f, 0.0f });
    titleText.SetColor(g_vec4White);
    titleText.SetText(L"Escape from Mother's Domain");

    startText.SetPosition({ 0.0f, -200.0f, 0.0f });
    startText.SetColor(g_vec4White);
    startText.SetText(L"PRESS A BUTTON");

    return true;
}

void Title::Update()
{
    if (g_pad[0]->IsTrigger(enButtonA))
    {
        NewGO<Explanation>(0);

        DeleteGO(this);
        return;
    }
}

void Title::Render(RenderContext& rc)
{
    titleText.Draw(rc);
    startText.Draw(rc);
}
