#pragma once
#include <memory>
#include "Scene.h"

// シーンの保持と切り替えを行う。
// 切り替えの要求は RequestChange で受け取り、フレームの終わり（EndFrame）で実際に切り替える。
class SceneManager
{
public:
	SceneManager() = default;
	~SceneManager();

	SceneManager(const SceneManager&) = delete;
	SceneManager& operator=(const SceneManager&) = delete;

	// 最初のシーンを作って Init する
	void Start(SceneId first, const SceneParam& param = SceneParam());

	void Update();
	void Draw();

	// フレームの終わりに呼ぶ。切り替え要求があればここで切り替える
	void EndFrame();

	// 終了時に呼ぶ。今のシーンの Finalize を行う
	void Finalize();

	// 切り替えを要求する（同じフレームで複数回呼んだ場合は最後の要求が有効）
	void RequestChange(SceneId next, const SceneParam& param = SceneParam());

private:
	std::unique_ptr<Scene> CreateScene(SceneId id);
	void ChangeScene(SceneId id, const SceneParam& param);

	std::unique_ptr<Scene> current_;
	bool hasRequest_ = false;
	SceneId requestId_ = SceneId::Title;
	SceneParam requestParam_;
};
