#pragma once

// 前方宣言
class Player;

// ================================
// コマンドの基底クラス
// ================================
class ICommand {
public:

    virtual ~ICommand() = default;

    // コマンドの実行
    virtual void Exec(Player& player) = 0;
};

// ================================
// 右移動コマンド
// ================================
class MoveRightCommand : public ICommand {
public:

    void Exec(Player& player) override;
};

// ================================
// 左移動コマンド
// ================================
class MoveLeftCommand : public ICommand {
public:

    void Exec(Player& player) override;
};