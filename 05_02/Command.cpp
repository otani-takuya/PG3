#include "Command.h"
#include "Player.h"

// ================================
// 右移動コマンドの実行
// ================================
void MoveRightCommand::Exec(Player& player) {

    player.MoveRight();
}

// ================================
// 左移動コマンドの実行
// ================================
void MoveLeftCommand::Exec(Player& player) {

    player.MoveLeft();
}