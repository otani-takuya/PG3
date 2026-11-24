#include "InputHandler.h"
#include <Novice.h>

// ================================
// Aキーへのコマンド割り当て
// ================================
void InputHandler::AssignMoveLeftCommand2PressKeyA() {

    pressKeyA_ =
        std::make_unique<MoveLeftCommand>();
}

// ================================
// Dキーへのコマンド割り当て
// ================================
void InputHandler::AssignMoveRightCommand2PressKeyD() {

    pressKeyD_ =
        std::make_unique<MoveRightCommand>();
}

// ================================
// キー入力の取得
// ================================
ICommand* InputHandler::HandleInput() {

    // Aキーが押されている場合
    if (Novice::CheckHitKey(DIK_A)) {
        return pressKeyA_.get();
    }

    // Dキーが押されている場合
    if (Novice::CheckHitKey(DIK_D)) {
        return pressKeyD_.get();
    }

    // 入力がない場合
    return nullptr;
}