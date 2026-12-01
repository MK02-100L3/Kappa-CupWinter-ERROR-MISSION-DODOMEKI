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
};

