#pragma once

// グリッドと画面の共通設定
namespace GridConfig {
    constexpr int kCellSize = 32;
    constexpr int kColumns = 40;
    constexpr int kRows = 20;
    constexpr int kWidth = kColumns * kCellSize;
    constexpr int kHeight = kRows * kCellSize;
    constexpr int kWindowHeight = 720;
    constexpr int kUnitCount = 5;
}
