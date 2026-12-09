#include "ResultScene.h"
#include "SceneManager.h"
#include "DxLib.h"

void ResultScene::Init(const SceneParam& param)
{
	prevSpace_ = true;
	receivedFrames_ = param.GetInt("frames", 0);
}

void ResultScene::Update()
{
	bool space = CheckHitKey(KEY_INPUT_SPACE) != 0;
	if (space && !prevSpace_)
	{
		GetManager().RequestChange(SceneId::Title);
	}
	prevSpace_ = space;
}

void ResultScene::Draw()
{
	SetFontSize(64);
	DrawString(100, 100, _T("RESULT"), GetColor(255, 255, 255));
	SetFontSize(32);
	DrawFormatString(100, 200, GetColor(200, 200, 200), _T("GAME FRAMES: %d"), receivedFrames_);
	DrawString(100, 250, _T("SPACE: TITLE"), GetColor(200, 200, 200));
}

void ResultScene::Finalize()
{
}
