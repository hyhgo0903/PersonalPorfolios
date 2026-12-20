#include "stdafx.h"
#include "playerBullet.h"

namespace
{
	// 포탄 종류별 설정. ID = 2 * 탱크종류 + (특수탄이면 1)
	struct playerBulletSpec
	{
		const char* imageKey;
		int width, height;
		float damage;
		int hits;		// 몇 번 때리고 사라지는지
	};
	const playerBulletSpec BULLET_SPEC[] =
	{
		{ "캐논일반", 23, 23, 45, 1 },	// 0 캐논 기본
		{ "캐논특수", 12, 12, 70, 1 },	// 1 캐논 특수
		{ "미탱일반", 27, 27, 10, 4 },	// 2 미사일 기본
		{ "미탱특수", 30, 30, 10, 4 },	// 3 미사일 특수 (유도)
		{ "멀탱일반", 29, 29, 12, 1 },	// 4 멀티 기본 (3발)
		{ "멀탱특수", 18, 18,  8, 1 },	// 5 멀티 특수 (9발)
		{ "슈탱일반", 33, 33, 10, 4 },	// 6 슈퍼 기본 (3발)
		{ "슈탱특수", 18, 19,  8, 1 },	// 7 슈퍼 특수 (9발, 유도)
	};
}

HRESULT playerBullet::init(int ID, float x, float y,
	float angle, float power, float damageCoefficient)
{ // 종류, 위치x, y, 각도, 파워, 데미지계수
	const playerBulletSpec& spec = BULLET_SPEC[ID];
	_ID = ID;	_x = x;	_y = y;
	_image = IMAGEMANAGER->findImage(spec.imageKey);
	_width = spec.width;	_height = spec.height;
	_damage = spec.damage * damageCoefficient;
	_hits = spec.hits;
	_rc = RectMakeCenter(_x, _y, _width, _height);
	_prevRc = _rc;
	_xSpd = power * cosf(angle);
	_ySpd = power * -sinf(angle);
	_isFire = true;
	_duration = _frameX = 0;
	_chase = false; // 유도탄이면 쫓아가고 있는지

	return S_OK;
}

void playerBullet::release()
{
}

void playerBullet::update()
{
	_prevRc = _rc;	// 렌더 보간용
	if (!_chase)
	{
		_ySpd += GRAVITY;
		_xSpd += _wind;
	}
	move();
	if (_hits < 1) _isFire = false; // 히트수 다 쓰면 이즈파이어 꺼줌
	_rc = RectMakeCenter(_x, _y, _width, _height);
	if (_ID > 1) // 다른건 8방향으로 쏜다
	{
		_angle = getAngle(0,0,_xSpd,_ySpd) + PI8;
		// 현재 각도를 도출하고 (1/8*π)만큼 더함
		if (_angle > 2 * PI) _angle -= 2 * PI;
		else if (_angle < 0) _angle += 2 * PI;
		// (-2π)~(2π)의 범위에 오도록 보정
		_frameX = int(4.0f*_angle / PI);
		// 이 값에 (1/4*π)만큼 나누어 프레임도출
	}
	else // 캐논탱은 뺑글뺑글
	{
		if (_duration % 3 == 0) ++_frameX;
		if (_frameX > 3) _frameX = 0;
	}
}

void playerBullet::render()
{
	RECT rc = renderRect(_prevRc, _rc);

	if (KEYMANAGER->isToggleKey(VK_TAB))	{Rectangle(getMemDC(), rc);}
	_image->frameRender(getMemDC(), rc.left, rc.top, _frameX, 0);
	if (_chase) FINDIMG("타겟")->resizedRender(getMemDC(), _targetRc.left, _targetRc.top, _targetRc.right - _targetRc.left, _targetRc.bottom - _targetRc.top);
}
