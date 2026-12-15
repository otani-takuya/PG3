#include "StageScene.h"
#include "GridConfig.h"
#include <Novice.h>
#include <iterator>
#include <utility>

void StageScene::Init() {
    commandHistory_.clear();
    commandHistoryItr_ = commandHistory_.end();
    inputHandler_ = StageSceneInputHandler{};
    selector_.Init();
}

void StageScene::Update() {
    inputHandler_.UpdateKeyState();

    // 選択モードに合わせて入力から生成するコマンドを切り替える。
    if (selector_.GetSelectMode() == Selector::SelectMode::SELECTOR) {
        ExecuteCommand(inputHandler_.SelectorHandleInput(&selector_));
    }
    else if (inputHandler_.CheckUndoStatus()) {
        // Undoと通常コマンドが同じフレームに実行されないようにする。
        Undo();
    }
    else {
        ExecuteCommand(inputHandler_.UnitHandleInput(
            selector_.GetSelectedUnitAddress(), &selector_));
    }
    selector_.Update();
}

void StageScene::ExecuteCommand(std::unique_ptr<IStageSceneCommand> command) {
    // 空マスでの選択や端での移動など、状態が変化しない操作は記録しない。
    if (!command || !command->Exec()) { return; }

    // Undo後に新しい操作をした場合、取り消し済みの履歴を削除する。
    // eraseの戻り値を使い、無効になったイテレータを再利用しない。
    commandHistoryItr_ = commandHistory_.erase(
        commandHistoryItr_, commandHistory_.end());
    commandHistory_.push_back(std::move(command));
    commandHistoryItr_ = commandHistory_.end();
}

void StageScene::Undo() {
    if (selector_.GetSelectMode() != Selector::SelectMode::UNIT ||
        commandHistoryItr_ == commandHistory_.begin()) {
        return;
    }

    auto previous = std::prev(commandHistoryItr_);
    // 選択コマンドまで戻ったら停止し、別のユニットの操作を取り消さない。
    if (!(*previous)->CanUndo()) { return; }
    (*previous)->Undo();
    commandHistoryItr_ = previous;
}

int StageScene::GetUndoCount() const {
    if (selector_.GetSelectMode() != Selector::SelectMode::UNIT) { return 0; }
    CommandHistory::const_iterator itr = commandHistoryItr_;
    int count = 0;
    while (itr != commandHistory_.cbegin()) {
        --itr;
        if (!(*itr)->CanUndo()) { break; }
        ++count;
    }
    return count;
}

void StageScene::Draw() const {
    DrawGrid();
    selector_.Draw();
    DrawGuide();
}

void StageScene::DrawGrid() const {
    Novice::DrawBox(0, 0, GridConfig::kWidth, GridConfig::kHeight,
        0.0f, 0x5886B0FF, kFillModeSolid);
    for (int x = 0; x <= GridConfig::kColumns; ++x) {
        const int px = x * GridConfig::kCellSize;
        Novice::DrawLine(px, 0, px, GridConfig::kHeight - 1, 0xDDE7F0FF);
    }
    for (int y = 0; y <= GridConfig::kRows; ++y) {
        const int py = y * GridConfig::kCellSize;
        Novice::DrawLine(0, py, GridConfig::kWidth - 1, py, 0xDDE7F0FF);
    }
}

void StageScene::DrawGuide() const {
    Novice::DrawBox(0, GridConfig::kHeight, GridConfig::kWidth,
        GridConfig::kWindowHeight - GridConfig::kHeight,
        0.0f, 0x000000FF, kFillModeSolid);
    if (selector_.GetSelectMode() == Selector::SelectMode::SELECTOR) {
        Novice::ScreenPrintf(32, 652,
            "WASD / arrow keys: move / space key: change unit mode");
        Novice::ScreenPrintf(32, 680,
            "In Selector Mode, you cannot use the 'Undo' action.");
    }
    else {
        Novice::ScreenPrintf(32, 652,
            "WASD / arrow keys: move / space key: change selector mode / ctrl+z: undo");
        Novice::ScreenPrintf(32, 680,
            "You have %d more 'UnDo' actions available.", GetUndoCount());
    }
}
