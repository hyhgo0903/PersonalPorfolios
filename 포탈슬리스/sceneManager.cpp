#include "stdafx.h"
#include "sceneManager.h"
#include "gameNode.h"

gameNode* sceneManager::_currentScene = NULL;

HRESULT sceneManager::init()
{
	_currentScene = NULL;

	return S_OK;
}

void sceneManager::release()
{
	if (_currentScene) _currentScene->release(); // 지금 씬만 init 된 상태 (나머지는 바꿀 때 이미 release 됨)
	for (auto& scene : _mSceneList) SAFE_DELETE(scene.second);
	_mSceneList.clear();
	_currentScene = NULL;
}

void sceneManager::update()
{
	if (_currentScene) _currentScene->update();
}

void sceneManager::render()
{
	if (_currentScene) _currentScene->render();
}

gameNode* sceneManager::addScene(string sceneName, gameNode* scene)
{
	if (!scene) return nullptr;

	_mSceneList.insert(make_pair(sceneName, scene));

	return scene;
}


HRESULT sceneManager::changeScene(string sceneName)
{
	return changeSceneWith(sceneName, [](gameNode* scene) { return scene->init(); });
}

HRESULT sceneManager::changeScene(string sceneName, int data)
{
	return changeSceneWith(sceneName, [data](gameNode* scene) { return scene->init(data); });
}

HRESULT sceneManager::changeSceneWith(const string& sceneName, const function<HRESULT(gameNode*)>& initScene)
{
	//찾고자 하는 씬이 존재하지 않으면 실패를 알린다
	mapSceneIter find = _mSceneList.find(sceneName);
	if (find == _mSceneList.end()) return E_FAIL;

	//찾고자 하는 씬이 현재 씬과 같으면 바꿀필요가 없음
	if (find->second == _currentScene) return S_OK;

	//새 씬 init이 성공해야 바꾼다
	if (FAILED(initScene(find->second))) return E_FAIL;

	//현재 씬의 릴리즈 함수를 실행시켜 메모리 해제를 하고 바꾸려는 씬을 현재씬으로
	if (_currentScene) _currentScene->release();
	_currentScene = find->second;
	TIMEMANAGER->resetFrameTime(); // 씬 init(로딩)에 걸린 시간은 버림

	return S_OK;
}
