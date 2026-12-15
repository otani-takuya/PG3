#pragma once
#include <array>
#include "GridConfig.h"
#include "Unit.h"

// ユニットの所有と選択状態を管理する。
class Selector {
public:
    enum class SelectMode { SELECTOR, UNIT };

    void Init();
    void Update();
    void Draw() const;

    bool Move(int x, int y);
    bool SelectUnit();
    void EndUnitMove();

    SelectMode GetSelectMode() const { return selectMode_; }
    Unit* GetSelectedUnitAddress() const { return selectedUnit_; }

private:
    int mapX_ = 2;
    int mapY_ = 3;
    SelectMode selectMode_ = SelectMode::SELECTOR;

    // 配列がユニットを所有する。selectedUnit_ は参照専用のポインタ。
    // 配列の要素は移動・削除しないため、コマンド内の参照も有効。
    std::array<Unit, GridConfig::kUnitCount> units_{};
    Unit* selectedUnit_ = nullptr;
};
