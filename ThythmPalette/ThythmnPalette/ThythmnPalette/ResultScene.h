#pragma once
#include "Scene.h"

class ResultScene : public Scene
{
public:
	explicit ResultScene(SceneManager& manager) : Scene(manager) {}

	void Init(const SceneParam& param) override;
	void Update() override;
	void Draw() override;
	void Finalize() override;

private:
	// TODO(05_03)：仮の操作（スペースキー）。InputManager（02_02）とボタン入力に置き換える
	bool prevSpace_ = true; // 入った直後は押しっぱなしを無視するため true から始める
	int receivedFrames_ = 0; // 仮：ゲームから受け取った値
};
