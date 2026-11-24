#include "StageScene.h"
#include <Novice.h>

// ================================
// 初期化
// ================================
void StageScene::Init() {

    // キーへのコマンド割り当て
    inputHandler_.AssignMoveLeftCommand2PressKeyA();
    inputHandler_.AssignMoveRightCommand2PressKeyD();

    // プレイヤーの初期化
    player_.Init();

    iCommand_ = nullptr;
}

// ================================
// 更新処理
// ================================
void StageScene::Update() {

    // 入力に対応するコマンドを取得
    iCommand_ = inputHandler_.HandleInput();

    // コマンドが存在する場合
    if (iCommand_ != nullptr) {

        // プレイヤーに対して実行
        iCommand_->Exec(player_);
    }

    // プレイヤーの更新
    player_.Update();
}

// ================================
// 描画処理
// ================================
void StageScene::Draw() {

    // プレイヤーの描画
    player_.Draw();

    // 操作説明
    Novice::ScreenPrintf(
        20, 20,
        "Command Pattern"
    );

    Novice::ScreenPrintf(
        20, 50,
        "A : Move Left"
    );

    Novice::ScreenPrintf(
        20, 70,
        "D : Move Right"
    );

    Novice::ScreenPrintf(
        20, 90,
        "ESC : Exit"
    );

    // コマンドの実行状態
    if (iCommand_ != nullptr) {

        Novice::ScreenPrintf(
            20, 120,
            "Command : Executing"
        );

    }
    else {

        Novice::ScreenPrintf(
            20, 120,
            "Command : None"
        );
    }
}