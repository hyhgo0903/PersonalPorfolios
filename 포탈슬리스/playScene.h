#pragma once
#include "gameNode.h"
#include "playerManager.h"
#include "UIManager.h"
#include "itemManager.h"
#include "bulletManager.h"
#include "enemyManager.h"

class playScene : public gameNode
{
private:	
	playerManager*	_pm;
	UIManager*		_um;
	itemManager*	_im;
	bulletManager*	_bm;
	enemyManager*	_em;
	int _scoreSum;
	int _goCount; // 카메라 안막혔는데 멍때릴경우 이게 계속 올라가며 일정시간 이상이면 재촉하는 그림이 나온다.
	int _goFrameX; // 재촉하는거 프레임용
	int _idleTime; // 이게 쌓여야 재촉을 함
	float _wind; // um의 바람값을 받아서 bm,im에 공급
	bool _showKeyHint; // 인터페이스 위 반투명 조작키 안내 표시 여부 (H로 토글)
	int _data;			// 이번 판 설정 (난이도*10 + 탱크) - 다시 시작용
	bool _paused;		// 일시정지 중인지
	int _pauseCursor;	// 일시정지 메뉴 커서 (0 계속하기, 1 다시 시작, 2 타이틀로, 3 게임 종료)
	static int _lastData; // 마지막으로 시작한 판 설정 (게임오버/승리 화면의 '다시 하기'용)
	static int _lastScore; // 마지막 판의 점수 (결과 화면이 랭킹에 넣는다)

public:
	playScene();
	~playScene();

	HRESULT init(int data);	//초기화 전용 함수
	HRESULT init();	//초기화 전용 함수
	virtual void release();	//메모리 해제 함수
	virtual void update();	//연산 전용
	virtual void render();	//그리기 전용

	void interfaceRender(); // 미니맵은 가장 마지막에 그려져야 하므로 여기서 가장 마지막에 그리기로 함

	void pauseUpdate();
	void pauseRender();
	static int getLastData() { return _lastData; }
	static int getLastScore() { return _lastScore; }
};

