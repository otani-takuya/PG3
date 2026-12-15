#pragma once

#include "Command.h"
#include <memory>

// ================================
// 入力管理クラス
// ================================
class InputHandler {
public:

    // 入力に対応するコマンドを取得
    ICommand* HandleInput();

    // キーへのコマンド割り当て
    void AssignMoveLeftCommand2PressKeyA();
    void AssignMoveRightCommand2PressKeyD();

private:

    // Aキーに割り当てるコマンド
    std::unique_ptr<ICommand> pressKeyA_;

    // Dキーに割り当てるコマンド
    std::unique_ptr<ICommand> pressKeyD_;
};