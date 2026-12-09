#include "GameScene.h"
#include "SceneManager.h"
#include "DxLib.h"

void GameScene::Init(const SceneParam&)
{
	prevSpace_ = true;
	frameCount_ = 0;
}

void GameScene::Update()
{
	++frameCount_;

	bool space = CheckHitKey(KEY_INPUT_SPACE) != 0;
	if (space && !prevSpace_)
	{
		// 仮：プレイしたフレーム数をリザルトへ渡す（値の受け渡しの確認用）
		SceneParam param;
		param.SetInt("frames", frameCount_);
		GetManager().RequestChange(SceneId::Result, param);
	}
	prevSpace_ = space;
}

void GameScene::Draw()
{
	SetFontSize(64);
	DrawString(100, 100, _T("GAME"), GetColor(255, 255, 255));
	SetFontSize(32);
	DrawFormatString(100, 200, GetColor(200, 200, 200), _T("FRAME: %d"), frameCount_);
	DrawString(100, 250, _T("SPACE: RESULT"), GetColor(200, 200, 200));
}

void GameScene::Finalize()
{
}
