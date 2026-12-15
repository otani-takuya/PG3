#include "Selector.h"
#include <Novice.h>
#include <algorithm>

void Selector::Init() {
    mapX_ = 2;
    mapY_ = 3;
    selectMode_ = SelectMode::SELECTOR;
    selectedUnit_ = nullptr;

    // 資料の実行画面に近い位置へ5体を配置する。
    const int positions[GridConfig::kUnitCount][2] = {
        {14, 2}, {14, 3}, {10, 4}, {9, 7}, {17, 18}
    };
    for (int i = 0; i < GridConfig::kUnitCount; ++i) {
        units_[i].Init(i, positions[i][0], positions[i][1]);
    }
}

void Selector::Update() {
    for (auto& unit : units_) {
        unit.Update();
    }
}

void Selector::Draw() const {
    for (const auto& unit : units_) {
        unit.Draw();
    }

    // UNITモードでは選択枠をユニットの現在位置に追従させる。
    int x = mapX_;
    int y = mapY_;
    if (selectedUnit_ != nullptr) {
        x = selectedUnit_->GetMapX();
        y = selectedUnit_->GetMapY();
    }
    const int left = x * GridConfig::kCellSize;
    const int top = y * GridConfig::kCellSize;
    Novice::DrawBox(left, top, GridConfig::kCellSize - 1,
        GridConfig::kCellSize - 1, 0.0f, 0xFF0000FF, kFillModeWireFrame);
}

bool Selector::Move(int x, int y) {
    if (selectMode_ != SelectMode::SELECTOR) { return false; }
    const int oldX = mapX_;
    const int oldY = mapY_;
    mapX_ = std::clamp(mapX_ + x, 0, GridConfig::kColumns - 1);
    mapY_ = std::clamp(mapY_ + y, 0, GridConfig::kRows - 1);
    return oldX != mapX_ || oldY != mapY_;
}

bool Selector::SelectUnit() {
    if (selectMode_ != SelectMode::SELECTOR) { return false; }
    for (auto& unit : units_) {
        if (unit.GetMapX() == mapX_ && unit.GetMapY() == mapY_) {
            selectedUnit_ = &unit;
            selectedUnit_->SetSelected(true);
            selectMode_ = SelectMode::UNIT;
            return true;
        }
    }
    return false;
}

void Selector::EndUnitMove() {
    if (selectedUnit_ == nullptr) { return; }
    mapX_ = selectedUnit_->GetMapX();
    mapY_ = selectedUnit_->GetMapY();
    selectedUnit_->SetSelected(false);
    selectedUnit_ = nullptr;
    selectMode_ = SelectMode::SELECTOR;
}
