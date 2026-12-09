#pragma once
#include "Scene.h"

class GameScene : public Scene
{
public:
	explicit GameScene(SceneManager& manager) : Scene(manager) {}

	void Init(const SceneParam& param) override;
	void Update() override;
	void Draw() override;
	void Finalize() override;

private:
	// TODO(05_03)：仮の操作（スペースキー）。InputManager（02_02）とボタン入力に置き換える
	bool prevSpace_ = true; // 入った直後は押しっぱなしを無視するため true から始める
	int frameCount_ = 0; // 仮：リザルトへ値を渡す確認用
};
