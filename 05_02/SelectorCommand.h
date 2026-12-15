#pragma once
#include "IStageSceneCommand.h"

class Selector;

class SelectorMoveCommand : public IStageSceneCommand {
public:
    SelectorMoveCommand(Selector* selector, int x, int y);
    bool Exec() override;
private:
    Selector* selector_; // 所有しない。
    int x_;
    int y_;
};

class SelectUnitCommand : public IStageSceneCommand {
public:
    explicit SelectUnitCommand(Selector* selector);
    bool Exec() override;
private:
    Selector* selector_; // 所有しない。
};
