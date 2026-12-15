#pragma once
#include <memory>
#include "IStageSceneCommand.h"

class Selector;
class Unit;

// 入力を操作コマンドに変換する。オブジェクトの状態は直接変更しない。
class StageSceneInputHandler {
public:
    void UpdateKeyState();
    std::unique_ptr<IStageSceneCommand> SelectorHandleInput(Selector* selector);
    std::unique_ptr<IStageSceneCommand> UnitHandleInput(Unit* unit, Selector* selector);
    bool CheckUndoStatus() const;
    bool CheckExitStatus() const;

private:
    bool IsTriggered(int key) const;
    bool GetMoveDirection(int& x, int& y) const;
    char keys_[256]{};
    char preKeys_[256]{};
};
