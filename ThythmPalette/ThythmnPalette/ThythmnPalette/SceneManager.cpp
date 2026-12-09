#include "SceneManager.h"
#include "TitleScene.h"
#include "GameScene.h"
#include "ResultScene.h"

SceneManager::~SceneManager()
{
	Finalize();
}

void SceneManager::Start(SceneId first, const SceneParam& param)
{
	ChangeScene(first, param);
}

void SceneManager::Update()
{
	if (current_)
	{
		current_->Update();
	}
}

void SceneManager::Draw()
{
	if (current_)
	{
		current_->Draw();
	}
}

void SceneManager::EndFrame()
{
	if (!hasRequest_)
	{
		return;
	}
	hasRequest_ = false;
	// 切り替え中に新しい要求が来ても消えないよう、先に取り出しておく
	SceneParam param = std::move(requestParam_);
	requestParam_ = SceneParam();
	ChangeScene(requestId_, param);
}

void SceneManager::Finalize()
{
	if (current_)
	{
		current_->Finalize();
		current_.reset();
	}
	hasRequest_ = false;
}

void SceneManager::RequestChange(SceneId next, const SceneParam& param)
{
	hasRequest_ = true;
	requestId_ = next;
	requestParam_ = param;
}

std::unique_ptr<Scene> SceneManager::CreateScene(SceneId id)
{
	switch (id)
	{
	case SceneId::Title:  return std::make_unique<TitleScene>(*this);
	case SceneId::Game:   return std::make_unique<GameScene>(*this);
	case SceneId::Result: return std::make_unique<ResultScene>(*this);
	}
	return nullptr;
}

void SceneManager::ChangeScene(SceneId id, const SceneParam& param)
{
	if (current_)
	{
		current_->Finalize();
		current_.reset();
	}
	current_ = CreateScene(id);
	if (current_)
	{
		current_->Init(param);
	}
}
