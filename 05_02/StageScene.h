#pragma once
#include <list>
#include <memory>
#include "Selector.h"
#include "StageSceneInputHandler.h"

class StageScene {
public:
    void Init();
    void Update();
    void Draw() const;
    bool IsExitRequested() const { return inputHandler_.CheckExitStatus(); }

private:
    using CommandHistory = std::list<std::unique_ptr<IStageSceneCommand>>;

    void ExecuteCommand(std::unique_ptr<IStageSceneCommand> command);
    void Undo();
    int GetUndoCount() const;
    void DrawGrid() const;
    void DrawGuide() const;

    // 履歴内のコマンドが参照するため、Selectorを履歴より先に宣言する。
    // 破棄は宣言の逆順なので、コマンドが先に破棄される。
    Selector selector_;
    StageSceneInputHandler inputHandler_;
    CommandHistory commandHistory_;
    // 次に実行する位置を表す。end() は全コマンド実行済み。
    CommandHistory::iterator commandHistoryItr_ = commandHistory_.end();
};
