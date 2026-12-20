#include "stdafx.h"
#include "enemy.h"

HRESULT enemy::init()
{
	return S_OK;
}

void enemy::release()
{
	SAFE_DELETE(_hpBar);
}

void enemy::update()
{
}

void enemy::render()
{
}

void enemy::commonInit()
{
	_frameX = _frameCount = _fireReady = 0;
	_duration = -100 + rand() % 200;
	_alphaValue = 255;
	_hpBarOffsetY = 12;
	_appear = true;
	_arrived = false;
}

void enemy::commonUpdate()
{
	if (_duration < 1000 && _arrived && _alphaValue >= 255) _duration++;
	else _duration = 0; // 0~999까지 계속 돎(이걸 토대로 공격이나 이동)
	_hpBar->setGauge(_currentHP, _maxHP); // 위치는 렌더할 때 보간된 위치로 붙인다

	if (_currentHP <= 0)
	{
		_currentHP = 0;
		_duration = -1; // 더이상 공격이나 이동 안하게
		_alphaValue -= 5; // 스무스하게 꺼준다
	}
	if (_alphaValue <= 0) _appear = false;

}

void enemy::commonRender(const RECT& rc)
{
	_hpBar->setPoint((rc.left + rc.right) / 2, rc.top - _hpBarOffsetY);
	_hpBar->update();
	_hpBar->render();

	if (KEYMANAGER->isToggleKey(VK_TAB)) Rectangle(getMemDC(), rc);
}
