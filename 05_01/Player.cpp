#include "Player.h"
#include <Novice.h>

// ================================
// 初期化
// ================================
void Player::Init() {

    posX_ = 640.0f;
    posY_ = 360.0f;
    speed_ = 5.0f;
}

// ================================
// 更新処理
// ================================
void Player::Update() {

    // 画面左端の制限
    if (posX_ < kSize / 2.0f) {
        posX_ = kSize / 2.0f;
    }

    // 画面右端の制限
    if (posX_ > 1280.0f - kSize / 2.0f) {
        posX_ = 1280.0f - kSize / 2.0f;
    }
}

// ================================
// 描画処理
// ================================
void Player::Draw() {

    Novice::DrawBox(
        static_cast<int>(posX_ - kSize / 2.0f),
        static_cast<int>(posY_ - kSize / 2.0f),
        kSize,
        kSize,
        0.0f,
        0x55B8E9FF,
        kFillModeSolid
    );

    Novice::ScreenPrintf(
        20, 680,
        "Position X : %.1f",
        posX_
    );
}

// ================================
// 右移動
// ================================
void Player::MoveRight() {

    posX_ += speed_;
}

// ================================
// 左移動
// ================================
void Player::MoveLeft() {

    posX_ -= speed_;
}