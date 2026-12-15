#include "UnitCommand.h"
#include "Unit.h"
#include "Selector.h"

UnitMoveCommand::UnitMoveCommand(Unit* unit, int x, int y)
    : unit_(unit), x_(x), y_(y) {}

bool UnitMoveCommand::Exec() {
    if (unit_ == nullptr) { return false; }
    // 逆方向に動かすのではなく、実行前の座標を保存する。
    previousX_ = unit_->GetMapX();
    previousY_ = unit_->GetMapY();
    executed_ = unit_->Move(x_, y_);
    return executed_;
}

void UnitMoveCommand::Undo() {
    if (unit_ != nullptr && executed_) {
        unit_->SetPosition(previousX_, previousY_);
        executed_ = false;
    }
}

UnitMoveEndCommand::UnitMoveEndCommand(Unit* unit, Selector* selector)
    : unit_(unit), selector_(selector) {}

bool UnitMoveEndCommand::Exec() {
    if (unit_ == nullptr || selector_ == nullptr ||
        selector_->GetSelectedUnitAddress() != unit_) {
        return false;
    }
    unit_->MoveEnd(selector_);
    return true;
}
