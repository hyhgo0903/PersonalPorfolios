#include "stdafx.h"
#include "playScene.h"

namespace
{
	// 미니맵 점을 칠할 색 : 만들 때 붓을 고르고, 범위를 벗어나면 원래대로 돌려놓는다
	class minimapPaint
	{
		HDC _dc;
		HBRUSH _brush, _oldBrush;
		HPEN _pen, _oldPen;
	public:
		minimapPaint(HDC dc, COLORREF color) : _dc(dc)
		{
			_brush = CreateSolidBrush(color);
			_oldBrush = (HBRUSH)SelectObject(_dc, _brush);
			_pen = CreatePen(PS_NULL, 1, RGB(0, 0, 0)); // 테두리 없이
			_oldPen = (HPEN)SelectObject(_dc, _pen);
		}
		~minimapPaint()
		{
			SelectObject(_dc, _oldBrush);	DeleteObject(_brush);
			SelectObject(_dc, _oldPen);		DeleteObject(_pen);
		}
	};
}

void playScene::interfaceRender()
{
	HDC dc = getMemDC();
	CAMERAMANAGER->minimap(dc, 645, 5, 150, 100, false);

	{ // 미니맵 : 아군 (초록)
		minimapPaint paint(dc, RGB(0, 255, 0));
		for (playerBullet* b : _bm->getVPBullet()) CAMERAMANAGER->minimapObject(dc, b->getRect());
		CAMERAMANAGER->minimapObject(dc, _pm->getRect());
	}
	{ // 미니맵 : 적군 (빨강)
		minimapPaint paint(dc, RGB(255, 0, 0));
		for (flyingEnemy* e : _em->getVFEnemy()) CAMERAMANAGER->minimapObject(dc, e->getMinimapRect());
		for (groundEnemy* e : _em->getVGEnemy()) CAMERAMANAGER->minimapObject(dc, e->getRect());
		for (enemyBullet* b : _bm->getVEBullet()) CAMERAMANAGER->minimapObject(dc, b->getRect());
	}
	{ // 미니맵 : 아이템과 보급 헬기 (노랑)
		minimapPaint paint(dc, RGB(255, 255, 0));
		for (droppedItem* item : _im->getVDroppedItem()) CAMERAMANAGER->minimapObject(dc, item->getRect());
		CAMERAMANAGER->minimapObject(dc, _im->getRect());
	}

	LineMake(dc, GETCAM + 645, 5, GETCAM + 795, 5);
	LineMake(dc, GETCAM + 645, 5, GETCAM + 645, 85); // 미니맵을 파고들길래 마지막으로 미니맵좌상단만 덧그려줌
	// 가끔 캐릭터가 인터페이스 창 위에 있어서 덧그리기
	FINDIMG("인터페이스덧그리기")->render(dc, GETCAM, 399);

	// _scoreSum 계산은 update에서 (렌더는 틱보다 드물게 돌 수 있으므로 읽기만)
	drawScore3(dc, GETCAM + 714, WINSIZEY - 100, _scoreSum);

	if (CAMERAMANAGER->getCameraLock() == false && _idleTime > 600)
	{ // 한동안 앞으로 안 가면 재촉
		FINDIMG("고")->frameRender(dc, GETCAM + 740, 200, _goFrameX, 0);
	}
}
