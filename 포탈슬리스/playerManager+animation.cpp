#include "stdafx.h"
#include "playerManager.h"

// 탱크 애니메이션 : 프레임 진행, 상태 바뀔 때 시작 프레임, 그리기(픽셀 정밀조정 값)

namespace
{
	// 시트는 윗줄이 오른쪽, 아랫줄이 왼쪽 그림. 오른쪽은 프레임이 올라가고 왼쪽은 내려간다
	struct tankAnimSpec
	{
		const char* imageKey;
		int frames;					// 프레임 수
		int rightStart, leftStart;	// 동작을 시작할 때의 프레임
		int rightOffX, leftOffX;	// 그림 위치 보정 (충돌 사각형 기준)
		int offY;
	};

	// [탱크 종류 CANNON, MISSILE, MULTI, SUPER][동작 0 대기, 1 이동, 2 공격]
	const tankAnimSpec TANK_ANIM[4][3] =
	{
		{ // 캐논
			{ "캐논아이들", 39, 0, 38, -19, -15, -68 },
			{ "캐논이동",    7, 0,  6, -44, -17, -10 },
			{ "캐논공격",    5, 0,  4, -60, -62, -35 },
		},
		{ // 미사일
			{ "미탱아이들", 24, 0, 23, -27,  -4, -22 },
			{ "미탱이동",    4, 0,  3, -55, -47, -22 },
			{ "미탱공격",    7, 0,  6, -53, -30, -47 },
		},
		{ // 멀티 (공격 모션은 오른쪽 5번, 왼쪽 7번 프레임부터)
			{ "멀탱아이들", 10, 0,  9,  -2,   0, -10 },
			{ "멀탱이동",    8, 0,  7,  -2,   0,  -5 },
			{ "멀탱공격",   13, 5,  7,  -3,  -2, -32 },
		},
		{ // 슈퍼
			{ "슈탱아이들",  7, 0,  6,   3,   3,   0 },
			{ "슈탱이동",    7, 0,  6,   3,   3,   0 },
			{ "슈탱공격",    8, 0,  7,   3, -15, -28 },
		},
	};

	const int ACTION_ATTACK = 2;
	inline int actionOf(state s) { return s / 2; }			// 0 대기, 1 이동, 2 공격
	inline bool isLeftState(state s) { return s % 2 == 1; }
}

void playerManager::loadTankImages()
{
	for (int t = 0; t < 4; ++t)
		for (int a = 0; a < 3; ++a)
			_tankImage[t][a] = IMAGEMANAGER->findImage(TANK_ANIM[t][a].imageKey);
}

void playerManager::animationUpdate()
{
	if (_tank.aniCount < 6) { _tank.aniCount++; return; } // 6틱(0.1초)마다 갱신
	_tank.aniCount = 0;

	const int action = actionOf(_tank.state);
	const tankAnimSpec& anim = TANK_ANIM[_tank.type][action];
	if (!isLeftState(_tank.state))
	{
		if (++_tank.frameX < anim.frames) return;
		if (action == ACTION_ATTACK) { _tank.state = RIGHTIDLE; stateChange(); } // 공격은 한 번 하고 대기로
		else _tank.frameX = 0;
	}
	else
	{
		if (--_tank.frameX >= 0) return;
		if (action == ACTION_ATTACK) { _tank.state = LEFTIDLE; stateChange(); }
		else _tank.frameX = anim.frames - 1;
	}
}

// 상태 바뀔때마다 소환할 것. 상태 바꿀때 초기 프레임 맞춰주는 함수
void playerManager::stateChange()
{
	const tankAnimSpec& anim = TANK_ANIM[_tank.type][actionOf(_tank.state)];
	_tank.frameX = isLeftState(_tank.state) ? anim.leftStart : anim.rightStart;
}

void playerManager::stateRender(const RECT& rc)
{
	const int action = actionOf(_tank.state);
	const tankAnimSpec& anim = TANK_ANIM[_tank.type][action];
	const bool left = isLeftState(_tank.state);
	_tankImage[_tank.type][action]->alphaFrameRender(getMemDC(),
		rc.left + (left ? anim.leftOffX : anim.rightOffX), rc.top + anim.offY,
		_tank.frameX, left ? 1 : 0, _alphaValue);
}
