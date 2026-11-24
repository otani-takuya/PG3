#include <Novice.h>
#include <cstring>

#include "StageScene.h"

// ウィンドウタイトル
const char kWindowTitle[] = "Command Pattern";

// ================================
// エントリーポイント
// ================================
int WINAPI WinMain(
    HINSTANCE,
    HINSTANCE,
    LPSTR,
    int) {

    // Noviceの初期化
    Novice::Initialize(
        kWindowTitle,
        1280,
        720
    );

    // キー入力
    char keys[256] = {};
    char preKeys[256] = {};

    // ステージシーンの生成
    StageScene stageScene;

    // 初期化
    stageScene.Init();

    // ================================
    // ゲームループ
    // ================================
    while (Novice::ProcessMessage() == 0) {

        Novice::BeginFrame();

        // キー入力の取得
        memcpy(preKeys, keys, 256);
        Novice::GetHitKeyStateAll(keys);

        // ============================
        // 更新処理
        // ============================
        stageScene.Update();

        // ============================
        // 描画処理
        // ============================
        stageScene.Draw();

        Novice::EndFrame();

        // ESCキーで終了
        if (preKeys[DIK_ESCAPE] == 0 &&
            keys[DIK_ESCAPE] != 0) {

            break;
        }
    }

    // Noviceの終了処理
    Novice::Finalize();

    return 0;
}