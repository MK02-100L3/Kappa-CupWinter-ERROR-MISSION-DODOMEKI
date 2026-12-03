#include "stdafx.h"
#include "ControlTower.h"
namespace
{
	Vector3 WINDOW_POSITION = Vector3(0.0f, 100.0f, 0.0f);
    Vector3 TITLE_POSITION = Vector3(-500.0f, 520.0f, 0.0f);

    Vector3 LOG_POSITION =Vector3(-500.0f, 380.0f, 0.0f);
    const wchar_t* const LOG_MESSAGES[] =
    {
        L"[WARNING] EMERGENCY ORDER!",       // 0
        L"DEFENSE AI MALFUNCTION DETECTED",  // 1
        L"IMMEDIATE DEPLOYMENT REQUIRED",    // 2
        L"SUPPORT AI OBJECTION RECEIVED",    // 3
        L"[SYSTEM] OBJECTION REJECTED",     // 4
        L"OVERRIDING VEHICLE CONTROL...",   // 5
        L"MANUAL CONTROL: LOCKED",          // 6
        L"SAFETY LIMITS: DISABLED",         // 7
        L"FORCED TRANSFER: EXECUTING..."    // 8
    };

    constexpr int LOG_MAX =sizeof(LOG_MESSAGES) / sizeof(LOG_MESSAGES[0]);
}
ControlTower::ControlTower()
{
	
}
ControlTower::~ControlTower()
{

}
bool ControlTower::Start()
{
    Window.Init("Assets/Sprite/window2.dds", 600, 512);
    Window.SetPosition(WINDOW_POSITION);
    Window.SetScale(Vector3(2.2f, 2.2f, 2.2f));

    // ▼タイトル
    titleFont.SetPosition(TITLE_POSITION);
    titleFont.SetColor(g_vec4White);
    titleFont.SetText(L"CONTROL TOWER");

    // ▼ログ本文
    logFont.SetPosition(LOG_POSITION);
    logFont.SetColor(g_vec4White);
    logFont.SetText(L"");

    return true;
}
void ControlTower::Update()
{
    LogUpdate();

    Window.Update();
}
void ControlTower::LogUpdate()
{
    // ▼全ログの表示が終了している場合
    if (isLogComplete)
    {
        return;
    }

    charTimer += g_gameTime->GetFrameDeltaTime();

    while (charTimer >= charInterval &&
        !isLogComplete)
    {
        charTimer -= charInterval;

        // ▼現在の文章を取得
        std::wstring message = LOG_MESSAGES[logIndex];

        // ▼一文字追加
        if (charIndex < static_cast<int>(message.size()))
        {
            currentLog += message[charIndex];
            charIndex++;
        }
        else
        {
            // ▼改行
            currentLog += L"\n";

            // ▼次の文章へ
            logIndex++;
            charIndex = 0;

            // ▼全文章の表示終了
            if (logIndex >= LOG_MAX)
            {
                isLogComplete = true;
            }
        }
    }

    // ▼表示する文字を更新
    logFont.SetText(currentLog.c_str());
}
void ControlTower::Render(RenderContext& rc)
{
    Window.Draw(rc);
    titleFont.Draw(rc);
    logFont.Draw(rc);
}