#pragma once
#include "IStageSceneCommand.h"

class Unit;
class Selector;

class UnitMoveCommand : public IStageSceneCommand {
public:
    UnitMoveCommand(Unit* unit, int x, int y);
    bool Exec() override;
    bool CanUndo() const override { return true; }
    void Undo() override;
private:
    Unit* unit_; // 所有しない。
    int x_;
    int y_;
    int previousX_ = 0;
    int previousY_ = 0;
    bool executed_ = false;
};

class UnitMoveEndCommand : public IStageSceneCommand {
public:
    UnitMoveEndCommand(Unit* unit, Selector* selector);
    bool Exec() override;
private:
    Unit* unit_; // 所有しない。
    Selector* selector_; // 所有しない。
};
