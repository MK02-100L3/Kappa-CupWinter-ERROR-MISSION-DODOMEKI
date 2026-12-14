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

    // ▼表示用スコアの初期化
    displayScore = 0.0f;
    isScoreCountEnd = false;
    // ▼生存時間の初期化
    displayTime = 0.0f;
    isTimeCountEnd = false;
    // ▼生存ボーナス初期化
    survivalBonus = 1.0f + gameTime / 30.0f;
    displayBonus = 1.0f;
    isBonusCountEnd = false;
    // ▼総合スコア初期化
    finalScore = static_cast<int>(totalScore * survivalBonus);
    displayFinalScore = 0.0f;
    isFinalScoreCountEnd = false;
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
    Score.SetColor(g_vec4White);

    // ▼タイトル復帰案内
    ReturnText.SetPosition({ 0.0f, -450.0f, 0.0f });
    ReturnText.SetColor(g_vec4White);
    ReturnText.SetPivot(0.5f, 0.5f);
    // ▼生存ボーナスUI
    Bonus.SetPosition({ 0.0f, -250.0f, 0.0f });
    Bonus.SetColor(g_vec4White);
    // ▼総合スコアUI
    FinalScore.SetPosition({ 0.0f, -350.0f, 0.0f });
    FinalScore.SetColor(g_vec4White);

    // ▼FontRender初期文字列
    ResultText.SetText(L"GAME OVER");
    Timer.SetText(L"TIME : 0.0");
    Kill1.SetText(L"WHITE CELL : 0");
    Kill2.SetText(L"HEL-T : 0");
    Score.SetText(L"SCORE : 0");
    Bonus.SetText(L"BONUS : x1.00");
    FinalScore.SetText(L"TOTAL SCORE : 0");
    ReturnText.SetText(L"B : TITLE");

    return true;
}
void result::Update()
{
    // ▼Bボタンでタイトルへ戻る
    if (g_pad[0]->IsTrigger(enButtonB))
    {
        NewGO<Title>(0);
        DeleteGO(this);
        return;
    }

    // ▼単純スコア集計
    if (!isScoreCountEnd)
    {
        CountScore();
    }
    // ▼生存ボーナス集計
    else if (!isBonusCountEnd)
    {
        CountBonus();
    }
    // ▼総合スコア集計
    else if (!isFinalScoreCountEnd)
    {
        CountFinalScore();
    }
}
void result::CountScore()
{
    if (totalScore > displayScore)
    {
        displayScore += static_cast<float>(totalScore) / 60.0f;
    }

    if (displayScore >= totalScore)
    {
        displayScore = static_cast<float>(totalScore);
        isScoreCountEnd = true;
        Score.SetColor(g_vec4Yellow);
    }
}
void result::CountTime()
{
    // ▼生存時間のカウントアップ
    if (gameTime > displayTime)
    {
        displayTime += 0.2f;
    }

    // ▼生存時間確定
    if (displayTime >= gameTime)
    {
        displayTime = gameTime;
        isTimeCountEnd = true;
        Timer.SetColor(g_vec4Yellow);
    }
}
void result::CountFinalScore()
{
    // ▼確定したスコアとボーナスから算出
    finalScore = static_cast<int>(
        totalScore * survivalBonus);

    // ▼カウントアップ
    if (finalScore > displayFinalScore)
    {
        displayFinalScore +=
            static_cast<float>(finalScore) / 60.0f;
    }

    // ▼総合スコア確定
    if (displayFinalScore >= finalScore)
    {
        displayFinalScore = static_cast<float>(finalScore);
        FinalScore.SetColor(g_vec4Yellow);
        isFinalScoreCountEnd = true;
    }
}
void result::CountBonus()
{
    if (survivalBonus > displayBonus)
    {
        displayBonus += (survivalBonus - 1.0f) / 60.0f;
    }

    if (displayBonus >= survivalBonus)
    {
        displayBonus = survivalBonus;
        isBonusCountEnd = true;
        Bonus.SetColor(g_vec4Yellow);
    }
}
void result::Render(RenderContext& rc)
{
    wchar_t text[128] = L"\0";

    // Survival time (minutes and seconds)
    const int totalSeconds = static_cast<int>(gameTime);
    const int minutes = totalSeconds / 60;
    const int seconds = totalSeconds % 60;
    swprintf_s(text, L"TIME : %02d:%02d", minutes, seconds);
    Timer.SetText(text);
    Timer.Draw(rc);

    // ▼白血球撃破数
    swprintf_s(text, L"WHITE CELL : %d", whiteCellKills);
    Kill1.SetText(text);
    Kill1.Draw(rc);

    // ▼ヘルT撃破数
    swprintf_s(text, L"HEL-T : %d", helTKills);
    Kill2.SetText(text);
    Kill2.Draw(rc);

    // ▼単純スコア
    swprintf_s(text, L"SCORE : %d",
        static_cast<int>(displayScore));

    Score.SetText(text);
    Score.Draw(rc);

    // ▼フラグ① ON：生存ボーナス表示
    if (isScoreCountEnd)
    {
        swprintf_s(text, L"BONUS : x%.2f",
            displayBonus);

        Bonus.SetText(text);
        Bonus.Draw(rc);
    }

    // ▼フラグ② ON：総合スコア表示
    //if (isBonusCountEnd)
    //{
    //    swprintf_s(text, L"TOTAL SCORE : %d",
    //        static_cast<int>(displayFinalScore));
    //    FinalScore.SetText(text);
    //    FinalScore.Draw(rc);
    //}
    // ▼総合スコア表示（動作確認用）
    if (isBonusCountEnd)
    {
        swprintf_s(text, L"TOTAL SCORE : %d", finalScore);

        FinalScore.SetText(text);
        FinalScore.Draw(rc);
    }
    // ▼タイトル復帰案内
    ReturnText.Draw(rc);
}
