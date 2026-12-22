#include "stdafx.h"
#include "enemyBullet.h"

namespace
{
	// 적 탄 종류별 설정
	struct enemyBulletSpec
	{
		const char* imageKey;
		int width, height;
		float damage;
		float speed;
		int frames;		// 애니메이션 프레임 수 (1이면 한 장)
		bool lobbed;	// 곡사(중력·바람 영향)
	};
	const enemyBulletSpec BULLET_SPEC[] =
	{
		{ "적총알1", 26, 18, 30, 12.f, 2, false },	// 0 루돌프포로 : 직사
		{ "적총알2", 16, 15, 30, 10.f, 6, true  },	// 1 산타 선물 : 곡사
		{ "적총알3", 26, 26, 20,  5.f, 1, false },	// 2 외계인 : 플레이어 쪽으로
		{ "적총알4", 21, 21, 20,  8.f, 1, false },	// 3 큰 UFO : 사방으로
		{ "적총알5", 24, 24, 20,  7.f, 1, false },	// 4 보스 : 플레이어 쪽으로
		{ "적총알6", 24, 24, 20,  7.f, 1, false },	// 5 보스 : 아무 방향
	};
}

HRESULT enemyBullet::init(int ID, float x, float y, int left, float angle)
{
	const enemyBulletSpec& spec = BULLET_SPEC[ID];
	_ID = ID;	_x = x;	_y = y;
	_image = IMAGEMANAGER->findImage(spec.imageKey);
	_width = spec.width;	_height = spec.height;
	_damage = spec.damage;
	_frameCountMax = spec.frames;
	_lobbed = spec.lobbed;
	if (_ID == 0) angle = 0; // 루돌프포로는 수평으로만 쏜다
	_xSpd = spec.speed * cosf(angle);
	_ySpd = -spec.speed * sinf(angle);
	if (_ID < 2 && left > 0) _xSpd *= -1; // 지상 적은 바라보는 쪽으로
	_rc = RectMakeCenter(_x, _y, _width, _height);
	_prevRc = _rc;
	_isFire = true;
	_duration = _frameX = 0;

	return S_OK;
}

void enemyBullet::release()
{

}

void enemyBullet::update()
{
	_prevRc = _rc;	// 렌더 보간용
	if (_lobbed)
	{ // 곡사포니깐..
		_ySpd += GRAVITY;
		_xSpd += _wind;
	}
	move();
	_rc = RectMakeCenter(_x, _y, _width, _height);

	if (_frameCountMax > 1)
	{
		if (_duration % 3 == 0) ++_frameX;
		if (_frameX >= _frameCountMax) _frameX = 0;
	}
}

void enemyBullet::render()
{
	RECT rc = renderRect(_prevRc, _rc);
	RECT temp;
	if (IntersectRect(&temp, &CAMERAMANAGER->getMinimapRC(), &rc)) return; // 미니맵이랑 겹치면 안그림
	if (KEYMANAGER->isToggleKey(VK_TAB))	{	Rectangle(getMemDC(), rc);	}
	if (_frameCountMax > 1) _image->frameRender(getMemDC(), rc.left, rc.top, _frameX, 0);
	else _image->render(getMemDC(), rc.left, rc.top);
}
