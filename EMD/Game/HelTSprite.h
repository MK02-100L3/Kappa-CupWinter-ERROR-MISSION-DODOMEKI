#pragma once

class PlayerSprite;

class HelTSprite : public IGameObject
{
public:
    HelTSprite();
    ~HelTSprite();

    bool Start();
    void Update();
    void Idle();
    void Move();
    void Render(RenderContext& rc);

    SpriteRender model;

    PlayerSprite* player = nullptr;

    Vector3 EnemyPos = Vector3::Zero;
    Vector3 displacement = Vector3::Zero;

    bool isMove = false;

    // Idle用
    int C = 1;
    float moved = 0.0f;
    float MoveDistance = 0.0f;
    float moveSpeed = 0.0f;

    // 追従用
    float FollowSpeed = 300.0f;
    float SearchDistance = 500.0f;


    float KeepDistance = 250.0f;

    // 移動制限


    float LimitX = 800.0f;
    float LimitY = 500.0f;
    bool IsBack() const
    {
        return Depth < 0.5f;
    }

    void DepthMove();
    void DrawSprite(RenderContext& rc);

    // 奥行き管理
    float Depth = 0.5f;
    float DepthAngle = 0.0f;
    float DepthSpeed = 1.0f;

    // 拡縮範囲
    float MinScale = 0.12f;
    float MaxScale = 0.36f;
};