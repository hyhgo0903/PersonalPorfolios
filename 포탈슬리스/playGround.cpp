#include "stdafx.h"
#include "playGround.h"

playGround::playGround()
{
}


playGround::~playGround()
{
}

HRESULT playGround::init()
{
	gameNode::init(true);
	imageInit();
	TIMEMANAGER->resetFrameTime(); // 이미지 로딩에 걸린 시간은 게임 시간으로 치지 않음	
	SCENEMANAGER->addScene("셀렉트씬", new selectScene);
	SCENEMANAGER->addScene("플레이씬", new playScene);
	SCENEMANAGER->addScene("게임오버씬", new resultScene("게임오버씬", false));
	SCENEMANAGER->addScene("승리씬", new resultScene("승리씬", true));
	SCENEMANAGER->changeScene("셀렉트씬");
	return S_OK;
}


void playGround::release()
{
	gameNode::release(); // 씬 매니저 해제도 여기서 함 (다시 부르면 빈 싱글톤이 새로 생김)
}

void playGround::update()
{
	gameNode::update();
	CAMERAMANAGER->savePrevious(); // 렌더 보간용 : 이번 틱 시작 시점 카메라 위치
	SCENEMANAGER->update();
}


void playGround::render()
{
	// 렌더 동안 GETCAM은 직전 틱~현재 틱 사이로 보간된 카메라 위치가 된다
	CAMERAMANAGER->beginRender(TIMEMANAGER->getInterpolationAlpha());
	PatBlt(getMemDC(), 0, 0, GETCAM+WINSIZEX, WINSIZEY, WHITENESS);
	//================ 위에 건들지 마라 ==============================
	SCENEMANAGER->render();
	//================= 아래도 건들지 마라 ==============================
	_backBuffer->render(getHDC(), 0, 0, GETCAM, CAMERAMANAGER->getCameraY(), WINSIZEX, WINSIZEY);
	CAMERAMANAGER->endRender();
}