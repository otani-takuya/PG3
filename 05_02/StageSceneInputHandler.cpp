#include "StageSceneInputHandler.h"
#include "SelectorCommand.h"
#include "UnitCommand.h"
#include <Novice.h>
#include <cstring>

void StageSceneInputHandler::UpdateKeyState() {
    std::memcpy(preKeys_, keys_, sizeof(keys_));
    Novice::GetHitKeyStateAll(keys_);
}

bool StageSceneInputHandler::IsTriggered(int key) const {
    return keys_[key] != 0 && preKeys_[key] == 0;
}

bool StageSceneInputHandler::GetMoveDirection(int& x, int& y) const {
    // 1回の入力につき1マスだけ移動する。
    x = 0;
    y = 0;
    if (IsTriggered(DIK_W) || IsTriggered(DIK_UP)) { y = -1; }
    else if (IsTriggered(DIK_S) || IsTriggered(DIK_DOWN)) { y = 1; }
    else if (IsTriggered(DIK_A) || IsTriggered(DIK_LEFT)) { x = -1; }
    else if (IsTriggered(DIK_D) || IsTriggered(DIK_RIGHT)) { x = 1; }
    return x != 0 || y != 0;
}

std::unique_ptr<IStageSceneCommand>
StageSceneInputHandler::SelectorHandleInput(Selector* selector) {
    if (IsTriggered(DIK_SPACE)) {
        return std::make_unique<SelectUnitCommand>(selector);
    }
    int x, y;
    if (GetMoveDirection(x, y)) {
        return std::make_unique<SelectorMoveCommand>(selector, x, y);
    }
    return nullptr;
}

std::unique_ptr<IStageSceneCommand>
StageSceneInputHandler::UnitHandleInput(Unit* unit, Selector* selector) {
    if (unit == nullptr) { return nullptr; }
    if (IsTriggered(DIK_SPACE)) {
        return std::make_unique<UnitMoveEndCommand>(unit, selector);
    }
    int x, y;
    if (GetMoveDirection(x, y)) {
        return std::make_unique<UnitMoveCommand>(unit, x, y);
    }
    return nullptr;
}

bool StageSceneInputHandler::CheckUndoStatus() const {
    const bool ctrl = keys_[DIK_LCONTROL] || keys_[DIK_RCONTROL];
    return ctrl && IsTriggered(DIK_Z);
}

bool StageSceneInputHandler::CheckExitStatus() const {
    return IsTriggered(DIK_ESCAPE);
}
