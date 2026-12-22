#include "stdafx.h"
#include "cameraManager.h"

// 개인적으로 만들어두었던 카메라 매니저에서
// y축 스크롤 기능을 뺀 상태로 가져옴


cameraManager::cameraManager()
{
}

cameraManager::~cameraManager()
{
}

HRESULT cameraManager::init()
{
	cameraLocation.x = cameraLocation.y = minimapHeight= minimapWidth= rangeX1 = rangeY1 = 0;
	rangeX2 = MAPSIZEX;	rangeY2 = MAPSIZEY;
	cameraLock = false;
	prevLocation = renderLocation = cameraLocation;
	isRendering = false;

	return S_OK;
}

void cameraManager::release()
{
}

// 카메라 x(접근자)
long cameraManager::getCameraX(){return isRendering ? renderLocation.x : cameraLocation.x;}

// 카메라 y(접근자)
long cameraManager::getCameraY(){return isRendering ? renderLocation.y : cameraLocation.y;}

// (필요시 쓸 것) 카메라 x를 바꿔줌(설정자)
// 씬 전환 등 순간이동이므로 직전 위치도 같이 맞춰서 보간되지 않게 한다
void cameraManager::setCameraX(long x) { cameraLocation.x = prevLocation.x = x; }
// (필요시 쓸 것) 카메라 y를 바꿔줌(설정자)
void cameraManager::setCameraY(long y) { cameraLocation.y = prevLocation.y = y; }

void cameraManager::beginRender(float alpha)
{
	renderLocation.x = lerpRound(prevLocation.x, cameraLocation.x, alpha);
	renderLocation.y = lerpRound(prevLocation.y, cameraLocation.y, alpha);
	isRendering = true;
}

// focusOnRect(RECT, x화면의 n분의1 지점까지 와야 스크롤할지, y화면의 n분의1 지점까지 와야 스크롤할지)
void cameraManager::focusOnRect(RECT & rc, int x)
{
	if (x < 2) x = 2; // 적절하지 않은 값 넣었으면 알아서 2로 바꿔줌
	// rc의 x중점이 카메라+(x-1)*윈사이즈/x보다 큰경우 오른쪽으로 카메라 이동
	if ((rc.left + rc.right) / 2 >= cameraLocation.x + WINSIZEX - WINSIZEX / x && !cameraLock)
	{
		if ((rc.left + rc.right) / 2 - (cameraLocation.x + WINSIZEX - WINSIZEX / x) <10) cameraLocation.x = (rc.left + rc.right) / 2 - WINSIZEX + WINSIZEX / x;
		// 가까이 있는거면 딱 붙여줌
		else cameraLocation.x += 10; // 멀리 떨어진거면 스무스하게 이동
	}
	if (cameraLocation.x < rangeX1) cameraLocation.x = rangeX1;
	if (cameraLocation.y < rangeY1) cameraLocation.y = rangeY1;
	if (cameraLocation.x > rangeX2 - WINSIZEX) cameraLocation.x = rangeX2 - WINSIZEX;
	if (cameraLocation.y > rangeY2 - WINSIZEY) cameraLocation.y = rangeY2 - WINSIZEY; // 예외처리
}


// 미니맵 틀을 그리는 함수 minimap(hdc, 생성할 x좌표, y좌표, 폭, 높이)
void cameraManager::minimap(HDC hdc, int x, int y, int width, int height, bool standardMap)
{
	minimapX = getCameraX() + x;
	minimapY = getCameraY() + y;
	minimapWidth = width;
	minimapHeight = height;
	Rectangle(hdc, minimapX, minimapY, minimapX + minimapWidth, minimapY + minimapHeight-20);
	minimapRC = { (int)minimapX, (int)minimapY, (int)minimapX + (int)minimapWidth, (int)minimapY + (int)minimapHeight - 20 };
	minimapBaseOnTotalMap = standardMap;
}

// 기존의 미니맵에 오브젝트를 추가 minimapObject(hdc, RECT)
int cameraManager::minimapObject(HDC hdc, const RECT& rc)
{
	if (minimapHeight == 0 || minimapWidth == 0) return 0; // 틀이 안 만들어졌다면 연산안함
	
	const long camX = getCameraX(), camY = getCameraY(); // 렌더 중에는 보간된 위치
	if (rc.left < camX || rc.right > camX + WINSIZEX ||
		rc.top < camY || rc.bottom > camY + WINSIZEY) return 0; // 맵밖 벗어나면 안 그려줌
	//보이는 맵 밖이므로 연산 안함
	Rectangle(hdc, minimapX + (rc.left - camX)*minimapWidth / WINSIZEX,
		minimapY + (rc.top - camY)*minimapHeight / WINSIZEY,
		minimapX + (rc.right - camX)*minimapWidth / WINSIZEX,
		minimapY + (rc.bottom - camY)*minimapHeight / WINSIZEY);
	return 1;
}

// vibrate(규모)
void cameraManager::vibrate(int magnitude)
{
	cameraLocation.x += rand() % (2 * magnitude + 1) - magnitude; // -mag~+mag까지 랜덤하게 이동
	if (cameraLocation.x < 0) cameraLocation.x = 0;
	if (cameraLocation.x > rangeX2-WINSIZEX) cameraLocation.x = rangeX2 - WINSIZEX;
}
