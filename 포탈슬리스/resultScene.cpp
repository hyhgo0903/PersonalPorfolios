#include "stdafx.h"
#include "resultScene.h"
#include "playScene.h"

resultScene::resultScene(const char* backgroundKey)
	: _backgroundKey(backgroundKey), _background(nullptr), _score(0), _highScore(0)
{
}

resultScene::~resultScene()
{
}

HRESULT resultScene::init()
{
	CAMERAMANAGER->setCameraX(0);
	_background = IMAGEMANAGER->findImage(_backgroundKey);
	// 기록.txt : 이번 점수, 최고 기록 (playScene::saveRecord가 씬 넘어가기 전에 저장)
	vector<string> vStr = TXTDATA->txtLoad("기록.txt");
	_score = vStr.size() > 0 ? atoi(vStr[0].c_str()) : 0;
	_highScore = vStr.size() > 1 ? atoi(vStr[1].c_str()) : 0;
	return S_OK;
}

void resultScene::release()
{
}

void resultScene::update()
{
	if (KEYMANAGER->isOnceKeyDown(VK_RETURN)) SCENEMANAGER->changeScene("셀렉트씬");	// 타이틀로
	else if (KEYMANAGER->isOnceKeyDown('R')) SCENEMANAGER->changeScene("플레이씬", playScene::getLastData()); // 같은 설정으로 다시
	else if (KEYMANAGER->isOnceKeyDown(VK_ESCAPE)) PostQuitMessage(0);
}

void resultScene::render()
{
	_background->render(getMemDC());
	drawScore3(getMemDC(), 441, 318, _score);
	drawScore3(getMemDC(), 441, 389, _highScore);
	if (_score == _highScore && _score != 0) FINDIMG("기록갱신")->render(getMemDC(), 530, 270); // 신기록
}
