#include "SelectorCommand.h"
#include "Selector.h"

SelectorMoveCommand::SelectorMoveCommand(Selector* selector, int x, int y)
    : selector_(selector), x_(x), y_(y) {}

bool SelectorMoveCommand::Exec() {
    return selector_ != nullptr && selector_->Move(x_, y_);
}

SelectUnitCommand::SelectUnitCommand(Selector* selector)
    : selector_(selector) {}

bool SelectUnitCommand::Exec() {
    return selector_ != nullptr && selector_->SelectUnit();
}
