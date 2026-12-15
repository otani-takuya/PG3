#include "Unit.h"
#include "Selector.h"
#include "GridConfig.h"
#include <Novice.h>
#include <algorithm>

void Unit::Init(int id, int x, int y) {
    id_ = id;
    SetPosition(x, y);
    isSelected_ = false;
}

void Unit::Update() {
    // ユニット固有の更新処理を追加するための関数。
}

void Unit::Draw() const {
    constexpr int kPadding = 4;
    const int x = mapX_ * GridConfig::kCellSize + kPadding;
    const int y = mapY_ * GridConfig::kCellSize + kPadding;
    const int size = GridConfig::kCellSize - kPadding * 2;
    Novice::DrawBox(x, y, size, size, 0.0f, 0xFFFFFFFF, kFillModeSolid);
}

bool Unit::Move(int x, int y) {
    const int oldX = mapX_;
    const int oldY = mapY_;
    SetPosition(mapX_ + x, mapY_ + y);
    return oldX != mapX_ || oldY != mapY_;
}

void Unit::MoveEnd(Selector* selector) {
    // 移動確定後はユニットの現在位置から選択を再開する。
    if (isSelected_ && selector != nullptr) {
        selector->EndUnitMove();
    }
}

void Unit::SetPosition(int x, int y) {
    // マップの外側へ移動しないように制限する。
    mapX_ = std::clamp(x, 0, GridConfig::kColumns - 1);
    mapY_ = std::clamp(y, 0, GridConfig::kRows - 1);
}
