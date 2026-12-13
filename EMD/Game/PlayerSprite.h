#pragma once

class PlayerSprite : public IGameObject
{
public:
    PlayerSprite() = default;
    ~PlayerSprite() = default;

    bool Start();
    void Update();
    void Move();
    void Render(RenderContext& rc);

    Vector3 GetPosition() const
    {
        return PlayerPos;
    }
    bool IsBack() const
    {
        return Depth < 0.5f;
    }

    void DrawSprite(RenderContext& rc);

private:
    SpriteRender model;

    Vector3 PlayerPos = Vector3::Zero;

    int Pc = 1;

    float ActionTimer = 0.0f;
    float ActionDuration = 0.0f;

    float PlayerSpeed = 250.0f;
    float PlayerAngle = 0.0f;

    void ChangeAction();

    float LimitX = 800.0f;
    float LimitY = 500.0f;
    // 奥行き表現
    float Depth = 0.5f;
    float DepthAngle = 0.0f;
    float DepthSpeed = 1.0f;

    float MinScale = 0.12f;
    float MaxScale = 0.36f;

    void DepthMove();
};