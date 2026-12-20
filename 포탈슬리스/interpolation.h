#pragma once
#include <cmath>
#include <cstdlib>
#include "timeManager.h"

//==================================
// ## 렌더 보간 (Render Interpolation) ##
//==================================
// 게임 로직은 고정 스텝(FIXED_TIMESTEP = 1/60초)으로만 진행되고, 렌더는 그보다 자주(고주사율)
// 또는 드물게(저사양) 일어난다. 그래서 그릴 때는 "직전 틱 상태(prev)"와 "현재 틱 상태(cur)" 사이를
// alpha(0~1)만큼 섞은 위치에 그린다. alpha는 다음 틱까지 남은 시간 비율 (timeManager가 계산).
//
// 사용법 : update() 맨 앞에서  _prevRc = _rc;   (이번 틱 시작 위치 기억)
//          render() 에서       RECT rc = renderRect(_prevRc, _rc);   로 그리기

// 한 틱에 이 이상 움직였으면 이동이 아니라 순간이동(리스폰, 화면 끝 고정 등)으로 보고 보간하지 않는다.
#define INTERPOLATION_SNAP_DISTANCE 100

inline float lerpf(float from, float to, float t) { return from + (to - from) * t; }

inline int lerpRound(int from, int to, float t)
{
	return static_cast<int>(floorf(lerpf(static_cast<float>(from), static_cast<float>(to), t) + 0.5f));
}

// 네 변을 각각 보간 (크기가 같은 RECT면 크기는 정확히 유지되고, 크기가 변하는 RECT도 자연스럽게 보간됨)
inline RECT lerpRect(const RECT& prev, const RECT& cur, float t)
{
	if (abs(cur.left - prev.left) > INTERPOLATION_SNAP_DISTANCE ||
		abs(cur.top - prev.top) > INTERPOLATION_SNAP_DISTANCE) return cur;

	RECT rc = { lerpRound(prev.left, cur.left, t), lerpRound(prev.top, cur.top, t),
		lerpRound(prev.right, cur.right, t), lerpRound(prev.bottom, cur.bottom, t) };
	return rc;
}

// 지금 프레임에 그릴 위치 (렌더 함수 안에서만 쓸 것)
inline RECT renderRect(const RECT& prev, const RECT& cur)
{
	return lerpRect(prev, cur, timeManager::getSingleton()->getInterpolationAlpha());
}

inline float renderLerp(float prev, float cur)
{
	if (fabsf(cur - prev) > INTERPOLATION_SNAP_DISTANCE) return cur;
	return lerpf(prev, cur, timeManager::getSingleton()->getInterpolationAlpha());
}

// 정수 픽셀 좌표가 필요할 때 (음수 좌표에서도 0 쪽으로 잘리지 않게 반올림)
inline int renderLerpRound(float prev, float cur)
{
	return static_cast<int>(floorf(renderLerp(prev, cur) + 0.5f));
}
