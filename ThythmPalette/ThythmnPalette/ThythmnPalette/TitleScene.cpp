#include "TitleScene.h"
#include "SceneManager.h"
#include "DxLib.h"

void TitleScene::Init(const SceneParam&)
{
	prevSpace_ = true;
}

void TitleScene::Update()
{
	bool space = CheckHitKey(KEY_INPUT_SPACE) != 0;
	if (space && !prevSpace_)
	{
		GetManager().RequestChange(SceneId::Game);
	}
	prevSpace_ = space;
}

void TitleScene::Draw()
{
	SetFontSize(64);
	DrawString(100, 100, _T("TITLE"), GetColor(255, 255, 255));
	SetFontSize(32);
	DrawString(100, 200, _T("SPACE: GAME / ESC: QUIT"), GetColor(200, 200, 200));
}

void TitleScene::Finalize()
{
}
