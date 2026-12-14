#pragma once

class result : public IGameObject
{
public:
    bool Start();
    void Update();
    void Render(RenderContext& rc);

    void Initialize(
        bool clear,
        float time,
        int score,
        int whiteCount,
        int helCount
    );

    bool isClear = false;

    float gameTime = 0.0f;
    int totalScore = 0;

    int whiteCellKills = 0;
    int helTKills = 0;

    FontRender ResultText;
    FontRender Score;
    FontRender Timer;
    FontRender Kill1;
    FontRender Kill2;
    FontRender ReturnText;
    // ▼基本スコア集計
    float displayScore = 0.0f;
    float scoreCountSpeed = 15.0f;
    bool isScoreCountEnd = false;
    float deltaTime;
    void CountScore();
    float time;
    // ▼生存ボーナス集計
    float survivalBonus = 1.0f;
    float displayBonus = 1.0f;
    float bonusCountSpeed = 0.005f;

    bool isBonusCountEnd = false;

    FontRender Bonus;

    void CountBonus();
    int bonusCount = 0;
    // ▼生存時間集計
    float displayTime = 0.0f;
    bool isTimeCountEnd = false;

    void CountTime();
    // ▼総合スコア集計
    int finalScore = 0;
    float displayFinalScore = 0.0f;
    float finalCountSpeed = 0.25f;

    bool isFinalScoreCountEnd = false;

    FontRender FinalScore;

    void CountFinalScore();
};

