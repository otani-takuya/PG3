#pragma once

// ================================
// プレイヤークラス
// ================================
class Player {
public:

    void Init();
    void Update();
    void Draw();

    // 移動命令
    void MoveRight();
    void MoveLeft();

private:

    // プレイヤーの座標
    float posX_ = 640.0f;
    float posY_ = 360.0f;

    // 移動速度
    float speed_ = 5.0f;

    // プレイヤーのサイズ
    static constexpr int kSize = 100;
};