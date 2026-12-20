#pragma once
#include "gameNode.h"

// 게임오버 / 승리 화면 : 배경만 다르고 나머지(점수 표시, 키)는 같다
class resultScene :	public gameNode
{
private:
	const char* _backgroundKey;	// 배경 이미지 키
	image* _background;
	int _score;
	int _highScore;

public:
	explicit resultScene(const char* backgroundKey);
	~resultScene();

	virtual HRESULT init();	//초기화 전용 함수
	virtual void release();	//메모리 해제 함수
	virtual void update();	//연산 전용
	virtual void render();	//그리기 전용
};
