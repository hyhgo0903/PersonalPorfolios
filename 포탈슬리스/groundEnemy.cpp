#include "stdafx.h"
#include "groundEnemy.h"

namespace
{
	// 지상 적 종류별 설정. [상태]는 IDLE, WALK, ATTACK / [방향]은 0 오른쪽, 1 왼쪽
	// 시트는 윗줄이 오른쪽, 아랫줄이 왼쪽 그림이다
	struct groundEnemySpec
	{
		const char* imageKey[3];
		int frames[3];		// 상태별 프레임 수
		int offX[3][2];		// 그림 위치 보정 [상태][방향]
		int offY[3];		// 그림 위치 보정 [상태]
		int fireFrame[2];	// 공격 모션 중 탄이 나가는 프레임 [방향]
		int width, height;	// 충돌 크기
		float hp;
	};
	const groundEnemySpec ENEMY_SPEC[] =
	{
		{ // 0 루돌프포로 : 직사
			{ "적1대기", "적1이동", "적1공격" }, { 10, 12, 21 },
			{ { 0, 0 }, { 0, 0 }, { -5, -49 } }, { -2, -3, 0 },
			{ 12, 7 }, 37, 46, 100
		},
		{ // 1 산타에리 : 곡사 3발
			{ "적2대기", "적2이동", "적2공격" }, { 4, 12, 9 },
			{ { 0, 0 }, { -2, -5 }, { -3, -25 } }, { 0, -4, -3 },
			{ 5, 4 }, 29, 38, 100
		},
	};
}

HRESULT groundEnemy::init(int ID, float x, float y)
{
	const groundEnemySpec& spec = ENEMY_SPEC[ID];
	commonInit();
	_arrived = _offGround = true;
	_state = IDLE;
	_ID = ID;		// 적의 종류
	_x = x; _y = y; _destX = GETCAM + 100 + rand()%650;
	_left = 1;
	_ySpd = 0.f;
	_currentHP = _maxHP = spec.hp;
	_width = spec.width;	_height = spec.height;
	for (int i = 0; i < 3; ++i) _image[i] = IMAGEMANAGER->findImage(spec.imageKey[i]);
	_rc = RectMakeCenter(_x, _y, _width, _height);
	_prevRc = _rc;
	_hpBar = new progressBar;
	_hpBar->init(_width+20, 10);

	return S_OK;
}

void groundEnemy::update()
{
	_prevRc = _rc;	// 렌더 보간용
	commonUpdate();
	pixelCollision();
	groundMove();
	_rc = RectMakeCenter(_x, _y, _width, _height);
	frameXUpdate();
	fireReady();
}

void groundEnemy::render()
{
	RECT rc = renderRect(_prevRc, _rc);
	commonRender(rc);
	stateRender(rc);
}

void groundEnemy::pixelCollision()
{
	if (_alphaValue < 255) return;
	const int probeY = _rc.bottom;
	for (int i = probeY - 4; i < probeY + 8; ++i)
	{
		if (getMapPixel(_x, i) != PIXEL_EMPTY && _y > 0) // 착지한 상태면
		{	//Y축은 해당 픽셀값에서 높이만큼 뺀다
			_offGround = false;
			_ySpd = 0;
			_y = i - _height / 2;
			break;
		}
		if (probeY + 7 == i) // 끝까지 갔는데 안착지한거
		{
			_ySpd -= GRAVITY;
		}
	}
	_y -= _ySpd;

}

void groundEnemy::frameXUpdate()
{
	if (_frameCount < 5) ++_frameCount;
	else
	{
		_frameCount = 0;
		if (_left <1) ++_frameX;
		else --_frameX;
	}
	const int frames = ENEMY_SPEC[_ID].frames[_state];
	if (_left < 1) // 오른쪽 -> 프레임이 올라간다. 끝을 넘으면 처음으로 (공격은 한 번 하고 대기로)
	{
		if (_frameX >= frames)
		{
			if (_state == ATTACK) { _state = IDLE; stateChange(); }
			else _frameX = 0;
		}
	}
	else if (_frameX < 0) // 왼쪽 -> 프레임이 내려간다. 처음을 넘으면 끝으로
	{
		if (_state == ATTACK) { _state = IDLE; stateChange(); }
		else _frameX = frames - 1;
	}
}

// 상태 바뀔때마다 소환할 것. 상태 바꿀때 초기 프레임 맞춰주는 함수
void groundEnemy::stateChange()
{
	_frameX = (_left < 1) ? 0 : ENEMY_SPEC[_ID].frames[_state] - 1;
}

void groundEnemy::stateRender(const RECT& rc)
{
	const groundEnemySpec& spec = ENEMY_SPEC[_ID];
	const int dir = (_left > 0) ? 1 : 0;
	_image[_state]->alphaFrameRender(getMemDC(), rc.left + spec.offX[_state][dir], rc.top + spec.offY[_state],
		_frameX, dir, _alphaValue);
}

void groundEnemy::fireReady() // 공격자세의 특정프레임에 도달했을때에 준비가 됨
{
	const int dir = (_left > 0) ? 1 : 0;
	if (_duration > 10 && _state == ATTACK && _frameX == ENEMY_SPEC[_ID].fireFrame[dir])
	{
		_duration = 0;
		++_fireReady;
	}
}

void groundEnemy::groundMove()
{
	if (_alphaValue < 255 || _offGround)
	{ // 죽는놈은 이동안함
		_state = IDLE;
		stateChange();
		return;
	}	
	// 화면 왼쪽끝이면 붙여줌
	if (_rc.right < GETCAM) _x = GETCAM - _width / 2;

	if (_duration < 200 && _state != ATTACK &&
		(_destX - _x >= 10 || _destX - _x <= -10))
	{ // 목적지로 걸어간다
		if (_destX < _x) _left = 1;
		else _left = 0;
		if (_state != WALK)
		{
			_state = WALK;
			stateChange();
		}
		if (_left) _x -= 3;
		if (!_left) _x += 3;
	}
	if (_duration < 200 && _state != ATTACK &&
		(_destX - _x < 10 && _destX - _x > -10))
	{ // 도착했으면 플레이어를 보고 대기
		if (_playerX < _x) _left = 1;
		else _left = 0;
		if (_state != IDLE)
		{
			_state = IDLE;
			stateChange();
		}
	}
	if (_duration >= 200)
	{ // 때가 되면 공격하고 다음 목적지를 정한다
		if (_playerX < _x) _left = 1;
		else _left = 0;
		if (_state != ATTACK)
		{
			_state = ATTACK;
			stateChange();
		}
		_duration = 0;
		_destX = GETCAM + 100 + rand() % 650;
	}
}
