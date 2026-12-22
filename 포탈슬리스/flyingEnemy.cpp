#include "stdafx.h"
#include "flyingEnemy.h"

namespace
{
	// 비행 적 종류별 설정
	struct flyingEnemySpec
	{
		const char* imageKey;
		int frames;			// 애니메이션 프레임 수 (0이면 한 장짜리 그림)
		float hp;
		int width, height;	// 충돌 크기
		float destY;		// 처음 내려와서 멈출 높이
		float moveSpeed;	// 목적지로 움직이는 속도
		int imageOffX, imageOffY;	// 그림 위치 보정 (충돌 사각형 기준)
		int hpBarWidth;		// 0이면 충돌 너비
		int hpBarOffsetY;	// 체력바를 위로 얼마나 띄울지
	};
	const flyingEnemySpec ENEMY_SPEC[] =
	{
		{ "적3", 16,  100,  47,  40, 20, 4.0f,   0,   0,   0, 12 },	// 0 외계인
		{ "적4", 24, 1500, 163, 121, 61, 0.5f,   0,   0,   0, 12 },	// 1 큰 UFO (중간보스, 화면락)
		{ "적5",  0, 2000,  24,  20, 65, 0.5f, -98, -35, 220, 47 },	// 2 솔데로카 (보스, 화면락)
	};
}

HRESULT flyingEnemy::init(int ID, float x, float y)
{
	const flyingEnemySpec& spec = ENEMY_SPEC[ID];
	commonInit();
	_ID = ID;		// 적의 종류
	_x = x; _y = y;
	_phase = (_ID == 1) ? 2 : 0;
	_destinationCount = 300; // 도착후 한번 바꿔주기 위해
	_currentHP = _maxHP = spec.hp;
	_width = spec.width;	_height = spec.height;
	_destY = spec.destY;
	_hpBarOffsetY = spec.hpBarOffsetY;
	if (_ID == 0) _duration = rand() % 100; // 쫄병은 공격 타이밍을 흩어 놓는다
	_image = IMAGEMANAGER->findImage(spec.imageKey);
	_rc = RectMakeCenter(_x, _y, _width, _height);
	_prevRc = _rc;
	_hpBar = new progressBar;
	_hpBar->init(spec.hpBarWidth > 0 ? spec.hpBarWidth : _width, 10);

	return S_OK;
}

void flyingEnemy::update()
{
	_prevRc = _rc;	// 렌더 보간용
	commonUpdate();
	frameXUpdate();
	if (_rc.top < 10 && _ID != 0) _y += 0.5f; // 보스니까 무게감있게 천천히 등장
	if (_rc.top < 0 && _ID == 0) _y += 5.f;	// 쫄병은 빠르게 등장
	if (_rc.top >= 0) _arrived = true;
	if (_rc.right < GETCAM) _x = GETCAM - _width/2;
	flyingMove();
	_rc = RectMakeCenter(_x, _y, _width, _height);
	fireReady();
}

void flyingEnemy::render()
{
	const flyingEnemySpec& spec = ENEMY_SPEC[_ID];
	RECT rc = renderRect(_prevRc, _rc);
	const int x = rc.left + spec.imageOffX, y = rc.top + spec.imageOffY;
	if (spec.frames > 0) _image->alphaFrameRender(getMemDC(), x, y, _frameX, 0, _alphaValue);
	else _image->alphaRender(getMemDC(), x, y, _alphaValue);

	commonRender(rc);
}

RECT flyingEnemy::getMinimapRect() const
{
	const flyingEnemySpec& spec = ENEMY_SPEC[_ID];
	if (spec.frames > 0) return _rc;
	// 한 장짜리 그림(보스)은 충돌 크기가 그림보다 훨씬 작아서 그림 크기로 그린다
	return RectMake(_rc.left + spec.imageOffX, _rc.top + spec.imageOffY, _image->getWidth(), _image->getHeight());
}

void flyingEnemy::frameXUpdate()
{
	const int frames = ENEMY_SPEC[_ID].frames;
	if (frames == 0) return;
	if (_frameCount < 5) ++_frameCount;
	else
	{
		_frameCount = 0;
		++_frameX;
	}
	if (_frameX >= frames) _frameX = 0;
}

void flyingEnemy::fireReady()
{

	switch (_ID)
	{
	case 0:
		if (_duration > 200)
		{
			_duration = rand()%100;
			++_fireReady;
		}
		break;
	case 1:
		if (_duration > 150)
		{
			_duration = 0;
			++_fireReady;
		}
		break;
	case 2:
		if (_duration > 150 && _phase == 0)
		{ // 0페이즈 : 잠깐 쉬었다가 75발을 흩뿌림
			_duration = -100;
			_fireReady = 75;
		}
		if (_duration > 50 && _phase != 0)
		{ // 나머지 페이즈 : 조준탄 한 묶음
			_duration = 0;
			_fireReady = 1;
		}
		break;
	}
}

void flyingEnemy::flyingMove()
{
	if (!_arrived || _alphaValue < 255) return;
	if (_destinationCount < 200)
	{
		++_destinationCount;
		if (getDistance(_x, _y, _destX, _destY) > 20)
		{
			const float speed = ENEMY_SPEC[_ID].moveSpeed;
			const float angle = getAngle(_x, _y, _destX, _destY);
			_x += speed * cosf(angle);
			_y -= speed * sinf(angle);
		}
	}
	else
	{
		_destinationCount = rand()%100;
		_destX = GETCAM + rand() % 480 + 110;
		_destY = rand() % 50 + 70;
	}
}
