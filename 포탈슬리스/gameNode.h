#pragma once
#include "image.h"

#define GRAVITY 0.2f
#define SNOWMAX 25

//백버퍼라는 빈 비트맵 이미지를 하나 생성해둔다 (정의는 gameNode.cpp 한 곳에만)
extern image* _backBuffer;

// 맵픽셀(충돌용 그림)의 색 : 마젠타 = 빈 공간, 초록 = 땅, 청록 = 벽
#define PIXEL_EMPTY		RGB(255, 0, 255)
#define PIXEL_GROUND	RGB(0, 255, 0)
#define PIXEL_WALL		RGB(0, 255, 255)

// 맵픽셀의 (x, y) 색을 읽는다 (맵 밖이면 CLR_INVALID)
inline COLORREF getMapPixel(int x, int y)
{
	return GetPixel(FINDIMG("맵픽셀")->getMemDC(), x, y);
}

// 0~999 점수를 "숫자" 그림 세 자리로 그린다 (x는 첫 자리 왼쪽, 자리 간격 24)
void drawScore3(HDC hdc, int x, int y, int score);

class gameNode
{
private:
	HDC _hdc;
	bool _managerInit;		//매니저 초기화 할껀지 유무

public:
	gameNode();
	virtual ~gameNode();

	virtual HRESULT init();			//초기화 전용 함수
	virtual HRESULT init(bool managerInit);
	virtual HRESULT init(int x);    //여기서 만들어줘야하는구나..
	virtual void release();			//메모리 해제 함수
	virtual void update();			//연산 전용
	virtual void render();			//그리기 전용

	
	HDC getMemDC() { return _backBuffer->getMemDC(); }
	HDC getHDC() { return _hdc; }

	LRESULT MainProc(HWND, UINT, WPARAM, LPARAM);

};

