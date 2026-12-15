#pragma once

// ステージシーンで実行するコマンドの共通インターフェース
class IStageSceneCommand {
public:
    virtual ~IStageSceneCommand() = default;

    // 状態が変化した場合のみ true を返す。
    virtual bool Exec() = 0;

    // ユニット移動以外のコマンドは取り消さない。
    virtual bool CanUndo() const { return false; }
    virtual void Undo() {}
};
