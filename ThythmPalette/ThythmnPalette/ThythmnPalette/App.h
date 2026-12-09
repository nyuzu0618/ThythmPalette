#pragma once
#include "SceneManager.h"

// アプリ全体。DxLib の初期化・メインループ・終了処理を行う。
class App
{
public:
	// 基準解像度（描画はこのサイズで行う）
	static constexpr int kScreenWidth = 1920;
	static constexpr int kScreenHeight = 1080;
	static constexpr int kFps = 60;

	// 戻り値：成功なら true
	bool Init();
	void Run();
	void Finalize();

private:
	// 60FPS になるように、次のフレームの開始時刻まで待つ
	void WaitFrame();

	SceneManager sceneManager_;
	bool dxInitialized_ = false;
	long long nextFrameTime_ = 0; // マイクロ秒
};
