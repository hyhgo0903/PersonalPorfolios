#include "stdafx.h"
#include "timeManager.h"

timeManager::timeManager()
	: _timer(nullptr), _accumulator(0.0f), _alpha(0.0f),
	_tickCount(0), _tickRate(0), _tickRateTimer(0.0f)
{
}

timeManager::~timeManager()
{
}

HRESULT timeManager::init()
{
	_timer = new timer;
	_timer->init();
	_accumulator = _alpha = _tickRateTimer = 0.0f;
	_tickCount = _tickRate = 0;

	return S_OK;
}

void timeManager::release()
{
	if (_timer != nullptr)
	{
		SAFE_DELETE(_timer);
	}
}

void timeManager::update(float lock)
{
	if (_timer == nullptr) return;

	_timer->tick(lock);

	float frameTime = _timer->getElapsedTime();
	if (frameTime > MAX_FRAME_TIME) frameTime = MAX_FRAME_TIME;
	_accumulator += frameTime;

	_tickRateTimer += frameTime;
	if (_tickRateTimer >= 1.0f)
	{
		_tickRate = _tickCount;
		_tickCount = 0;
		_tickRateTimer -= 1.0f;
	}
}

bool timeManager::consumeFixedStep()
{
	if (_accumulator >= FIXED_TIMESTEP)
	{
		_accumulator -= FIXED_TIMESTEP;
		++_tickCount;
		return true;
	}
	// 이번 프레임에 돌릴 틱을 다 돌렸으면, 남은 시간 비율이 곧 보간 비율
	_alpha = _accumulator / FIXED_TIMESTEP;
	return false;
}

void timeManager::render(HDC hdc)
{
	char str[256];
	string frameRate;
	SetBkMode(hdc, TRANSPARENT);

#ifdef _DEBUG
	{
		wsprintf(str, "framePerSec(FPS) : %d", _timer->getFrameRate());
		TextOut(hdc, GETCAM, 0, str, strlen(str));

		sprintf_s(str, "worldTime : %f", _timer->getWorldTime());
		TextOut(hdc, GETCAM, 20, str, strlen(str));

		sprintf_s(str, "elapsedTime : %f", _timer->getElapsedTime());
		TextOut(hdc, GETCAM, 40, str, strlen(str));

		sprintf_s(str, "logicTick/s : %d  (alpha %.2f)", _tickRate, _alpha);
		TextOut(hdc, GETCAM, 60, str, strlen(str));
	}
	#else
	{
		wsprintf(str, "framePerSec(FPS) : %d", _timer->getFrameRate());
		TextOut(hdc, GETCAM, 0, str, strlen(str));

		wsprintf(str, "logicTick/s : %d", _tickRate);
		TextOut(hdc, GETCAM, 20, str, strlen(str));
	}
#endif

}
