#pragma once
#include "singletonBase.h"
#include <string>
#include <map>
#include <functional>

class gameNode;

class sceneManager : public singletonBase<sceneManager>
{
public:
	typedef map<string, gameNode*> mapSceneList;
	typedef map<string, gameNode*>::iterator mapSceneIter;

private:
	static gameNode* _currentScene;

	mapSceneList _mSceneList;

public:
	HRESULT init();
	void release();
	void update();
	void render();

	//씬추가 함수
	gameNode* addScene(string sceneName, gameNode* scene);

	//씬 변경 함수 (data는 init(int)로 넘어간다)
	HRESULT changeScene(string sceneName);
	HRESULT changeScene(string sceneName, int data);

private:
	HRESULT changeSceneWith(const string& sceneName, const function<HRESULT(gameNode*)>& initScene);
public:

	sceneManager() {};
	~sceneManager() {};
};

