#include "stdafx.h"
#include "animation.h"

animation::animation()
	: _frameNum(0),
	_frameWidth(0),
	_frameHeight(0),
	_loop(FALSE),
	_frameUpdateSec(0),
	_elapsedSec(0),
	_nowPlayIndex(0),
	_play(FALSE)
{
}

animation::~animation()
{
}

HRESULT animation::init(int totalW, int totalH, int frameW, int frameH)
{
	_frameWidth = frameW;
	int _frameNumWidth = totalW / _frameWidth;

	_frameHeight = frameH;
	int _frameNumHeight = totalH / _frameHeight;

	_frameNum = _frameNumWidth * _frameNumHeight;

	for (int i = 0; i < _frameNumHeight; ++i)
	{
		for (int j = 0; j < _frameNumWidth; ++j)
		{
			POINT framePos;

			framePos.x = j * _frameWidth;
			framePos.y = i * _frameHeight;

			_frameList.push_back(framePos);
		}
	}

	//일단은 디폴트 애니메이션으루 두자
	setDefPlayFrame();

	return S_OK;
}

void animation::release()
{
}

void animation::setDefPlayFrame(BOOL reverse, BOOL loop)
{
	// 처음부터 끝까지. reverse면 끝에서 다시 처음 쪽으로 돌아온다 (0,1,2,...,n-1,n-2,...,1)
	_loop = loop;
	_playList.clear();

	for (int i = 0; i < _frameNum; ++i) _playList.push_back(i);
	if (reverse)
	{
		for (int i = _frameNum - 1; i > 0; --i) _playList.push_back(i);
	}
}

void animation::setPlayFrame(int* playArr, int arrLen, BOOL loop)
{
	_loop = loop;

	_playList.clear();

	for (int i = 0; i < arrLen; ++i)
	{
		_playList.push_back(playArr[i]);
	}
}

void animation::setPlayFrame(int start, int end, BOOL reverse, BOOL loop)
{
	// start부터 end 쪽으로 (start > end면 거꾸로). reverse면 다시 start 쪽으로 돌아온다
	_loop = loop;
	_playList.clear();

	if (start == end)
	{
		stop();
		return;
	}

	if (start > end)
	{ // 내려가는 구간은 end까지 포함
		for (int i = start; i >= end; --i) _playList.push_back(i);
		if (reverse)
		{
			for (int i = end + 1; i < start; ++i) _playList.push_back(i);
		}
	}
	else
	{ // 올라가는 구간은 end 직전까지
		for (int i = start; i < end; ++i) _playList.push_back(i);
		if (reverse)
		{
			for (int i = end - 1; i > start; --i) _playList.push_back(i);
		}
	}
}

void animation::setFPS(int framePerSec)
{
	_frameUpdateSec = 1.0f / framePerSec;
}

void animation::frameUpdate(float elapsedTime)
{
	if (_play)
	{
		_elapsedSec += elapsedTime;

		if (_elapsedSec >= _frameUpdateSec)
		{
			_elapsedSec -= _frameUpdateSec;
			_nowPlayIndex++;

			if (_nowPlayIndex == _playList.size())
			{
				if (_loop) _nowPlayIndex = 0;
				else
				{
					_nowPlayIndex--;
					_play = FALSE;
				}
			}
		}
	}
}

void animation::start()
{
	_play = TRUE;
	_nowPlayIndex = 0;
}

void animation::stop()
{
	_play = FALSE;
	_nowPlayIndex = 0;
}

void animation::pause()
{
	_play = FALSE;
}

void animation::resume()
{
	_play = TRUE;
}
