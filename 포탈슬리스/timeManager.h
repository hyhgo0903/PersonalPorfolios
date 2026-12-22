#pragma once
#include "singletonBase.h"
#include "timer.h"

//==================================
// ## 고정 스텝 (Fixed Timestep) ##
//==================================
// 게임의 모든 수치(중력 0.2, 이동 3px, 카운터 60 = 1초 ...)는 "1틱 = 1/60초" 기준으로 튜닝되어 있다.
// 그래서 로직은 실제 FPS와 상관없이 항상 이 간격으로만 진행시키고, 렌더만 자유롭게 돌린다.
#define FIXED_TIMESTEP (1.0f / 60.0f)
// 창을 드래그하거나 중단점에 걸려서 오래 멈췄다 돌아와도 한꺼번에 몰아서 돌리는 양의 상한
// (이게 없으면 따라잡느라 더 느려지는 "spiral of death"에 빠질 수 있음)
#define MAX_FRAME_TIME 0.25f
// 렌더 FPS 상한 (0이면 무제한). 로직 속도와는 무관하고, CPU/GDI 부하만 줄여준다.
#ifndef RENDER_FPS_LIMIT
#define RENDER_FPS_LIMIT 144.0f
#endif

class timeManager : public singletonBase<timeManager>
{
private:
	timer* _timer;

	float _accumulator;		// 아직 로직으로 소화하지 못한 시간
	float _alpha;			// 렌더 보간 비율 (0 = 직전 틱, 1 = 현재 틱)

	int _tickCount;			// 디버그 표시용 : 초당 로직 틱 수
	int _tickRate;
	float _tickRateTimer;

public:
	timeManager();
	~timeManager();

	HRESULT init();
	void release();
	void update(float lock = 0.0f);	// 프레임 시작 : 시간 측정 + 누적
	bool consumeFixedStep();
	// 로딩/창 드래그처럼 일부러 멈춘 구간은 따라잡지 않고 버린다 (안 보이는 틱 몰아치기 방지)
	void resetFrameTime() { if (_timer) _timer->resetLastTime(); _accumulator = 0.0f; }		// 로직 1틱을 돌릴 시간이 쌓였으면 꺼내고 true
	void render(HDC hdc);

	inline float getElapsedTime() const { return _timer->getElapsedTime(); }
	inline float getWorldTime() const { return _timer->getWorldTime(); }
	inline float getInterpolationAlpha() const { return _alpha; }
	// 일시정지처럼 틱이 멈춘 동안은 보간을 1(현재 위치)로 고정해야 오브젝트가 떨리지 않는다
	inline void setInterpolationAlpha(float alpha) { _alpha = alpha; }
	inline float getFixedTimeStep() const { return FIXED_TIMESTEP; }

};

