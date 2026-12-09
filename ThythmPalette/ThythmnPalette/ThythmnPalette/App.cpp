#include "App.h"
#include "DxLib.h"

namespace
{
	// ウィンドウ表示の倍率（描画は 1920x1080 のまま、表示だけ縮小する）
	constexpr double kWindowScale = 0.5;
}

bool App::Init()
{
	ChangeWindowMode(TRUE);
	SetGraphMode(kScreenWidth, kScreenHeight, 32);
	SetWindowSizeExtendRate(kWindowScale);
	SetMainWindowText(_T("ThythmPalette"));
	SetAlwaysRunFlag(TRUE);   // ウィンドウが非アクティブでも止めない
	SetWaitVSyncFlag(FALSE);  // FPS は WaitFrame で固定する（モニタのリフレッシュレートに左右されないため）
	SetOutApplicationLogValidFlag(FALSE);

	if (DxLib_Init() == -1)
	{
		return false;
	}
	dxInitialized_ = true;

	SetDrawScreen(DX_SCREEN_BACK);

	sceneManager_.Start(SceneId::Title);
	return true;
}

void App::Run()
{
	nextFrameTime_ = GetNowHiPerformanceCount();

	while (ProcessMessage() == 0)
	{
		// TODO(05_04)：ESC はメニューに置き換える
		if (CheckHitKey(KEY_INPUT_ESCAPE) != 0)
		{
			break;
		}

		ClearDrawScreen();

		sceneManager_.Update();
		sceneManager_.Draw();

		ScreenFlip();

		// シーンの切り替えはフレームの終わりで行う
		sceneManager_.EndFrame();

		WaitFrame();
	}
}

void App::Finalize()
{
	sceneManager_.Finalize();
	if (dxInitialized_)
	{
		DxLib_End();
		dxInitialized_ = false;
	}
}

void App::WaitFrame()
{
	constexpr long long kFrameTime = 1000000LL / kFps; // 1フレームの長さ（マイクロ秒）

	nextFrameTime_ += kFrameTime;
	long long now = GetNowHiPerformanceCount();

	// 大きく遅れた場合（ウィンドウのドラッグ中など）は、取り戻そうとせずに基準を今に合わせる
	if (now - nextFrameTime_ > kFrameTime * 5)
	{
		nextFrameTime_ = now;
		return;
	}

	// 残り 2ms 以上ある間は Sleep で待ち、最後は細かく待つ
	while (nextFrameTime_ - now > 2000)
	{
		WaitTimer(1);
		now = GetNowHiPerformanceCount();
	}
	while (GetNowHiPerformanceCount() < nextFrameTime_)
	{
	}
}
