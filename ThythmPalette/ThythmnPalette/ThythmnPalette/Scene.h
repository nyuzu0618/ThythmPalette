#pragma once
#include <string>
#include <unordered_map>

class SceneManager;

// シーンの種類
enum class SceneId
{
	Title,
	Game,
	Result,
};

// シーン切り替え時に次のシーンへ渡す値（例：ゲームの結果をリザルトへ）
// キー名と整数値の組で持つ。必要になったら型を増やす。
class SceneParam
{
public:
	void SetInt(const std::string& key, int value) { ints_[key] = value; }

	// 見つからないときは defaultValue を返す
	int GetInt(const std::string& key, int defaultValue = 0) const
	{
		auto it = ints_.find(key);
		return (it != ints_.end()) ? it->second : defaultValue;
	}

	bool Has(const std::string& key) const { return ints_.count(key) != 0; }

private:
	std::unordered_map<std::string, int> ints_;
};

// シーンの基底クラス
class Scene
{
public:
	explicit Scene(SceneManager& manager) : manager_(manager) {}
	virtual ~Scene() = default;

	Scene(const Scene&) = delete;
	Scene& operator=(const Scene&) = delete;

	virtual void Init(const SceneParam& param) = 0;
	virtual void Update() = 0;
	virtual void Draw() = 0;
	virtual void Finalize() = 0;

protected:
	SceneManager& GetManager() { return manager_; }

private:
	SceneManager& manager_;
};
