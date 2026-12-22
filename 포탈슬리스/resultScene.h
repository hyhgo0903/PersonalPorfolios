#pragma once
#include "gameNode.h"
#include "ranking.h"

// 게임오버 / 승리 화면
// TOP 10에 들면 먼저 이니셜 세 글자를 입력받고(PHASE_ENTRY), 그다음 랭킹표를 보여준다(PHASE_BOARD).
class resultScene :	public gameNode
{
private:
	enum phase { PHASE_ENTRY, PHASE_BOARD };

	const char* _backgroundKey;	// 배경 이미지 키
	bool _clear;				// 승리 화면인지
	image* _background;
	ranking _ranking;
	phase _phase;
	int _score;
	int _newRank;		// 이번 기록이 들어간 순위 (못 들었으면 -1)
	char _initials[4];	// 입력 중인 이니셜 (+ 끝의 '\0')
	int _slot;			// 입력 중인 자리 0~2
	int _blink;			// 깜빡임용 틱 카운터

	void entryUpdate();
	void confirmEntry();
	void drawRow(HDC hdc, int x, int y, int index);

public:
	resultScene(const char* backgroundKey, bool clear);
	~resultScene();

	virtual HRESULT init();	//초기화 전용 함수
	virtual void release();	//메모리 해제 함수
	virtual void update();	//연산 전용
	virtual void render();	//그리기 전용
};
