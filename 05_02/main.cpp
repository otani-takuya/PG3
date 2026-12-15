#include <Novice.h>
#include "GridConfig.h"
#include "StageScene.h"

const char kWindowTitle[] = "Command Pattern Advanced with Novice";

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    Novice::Initialize(kWindowTitle, GridConfig::kWidth,
        GridConfig::kWindowHeight);

    // シーンを先に破棄してからNoviceを終了する。
    {
        StageScene stageScene;
        stageScene.Init();
        while (Novice::ProcessMessage() == 0) {
            Novice::BeginFrame();
            stageScene.Update();
            stageScene.Draw();
            Novice::EndFrame();
            if (stageScene.IsExitRequested()) { break; }
        }
    }
    Novice::Finalize();
    return 0;
}
