#pragma once
#include "sound/SoundSource.h"
class PlayerSprite;
class HelTSprite;
class WhiteCellSprite;

class Title : public IGameObject
{
public:
    bool Start();
    void Update();
    void Render(RenderContext& rc);

private:
    SpriteRender title;

    FontRender titleText;
    FontRender startText;

    PlayerSprite* player = nullptr;
    HelTSprite* helT = nullptr;

    static constexpr int WhiteCellCount = 3;
    WhiteCellSprite* whiteCell[WhiteCellCount] = {};
    SoundSource* bgm = nullptr;
    bool BGM;
};
