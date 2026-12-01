#pragma once

class Explanation : public IGameObject
{
public:
    bool Start();
    void Update();
    void Render(RenderContext& rc);

    FontRender text1;
    FontRender text2;
    FontRender text3;
    FontRender text4;
    FontRender startText;

    float holdTime = 0.0f;
    bool released = false;
};