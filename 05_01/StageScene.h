#pragma once

#include "Player.h"
#include "Command.h"
#include "InputHandler.h"

// ================================
// ステージシーンクラス
// ================================
class StageScene {
public:

    void Init();
    void Update();
    void Draw();

private:

    // 入力管理
    InputHandler inputHandler_;

    // 実行するコマンド
    ICommand* iCommand_ = nullptr;

    // プレイヤー
    Player player_;
};