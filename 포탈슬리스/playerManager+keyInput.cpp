#include "stdafx.h"
#include "playerManager.h"
#include "itemManager.h"

// 키 입력은 여기에
void playerManager::keyInput()
{
	// 좌우 이동 (오른쪽은 청록 벽, 왼쪽은 초록 땅에 막힌다)
	if (KEYMANAGER->isStayKeyDown(VK_RIGHT)
		&& _tank.rc.right <= MAPSIZEX && _tank.rc.right <= GETCAM + WINSIZEX) // 카메라 고정했을떄도 밖에 안나오게
	{
		if (getMapPixel(_tank.rc.right + 1, _tank.y) != PIXEL_WALL)
		{
			runToward(true);
			_tank.x += moveSpeed();
			_tank.rc = RectMakeCenter(_tank.x, _tank.y, TANKWIDTH, TANKHEIGHT);
		}
	}
	if (KEYMANAGER->isStayKeyDown(VK_LEFT)
		&& !KEYMANAGER->isStayKeyDown(VK_RIGHT)
		&& _tank.rc.left > GETCAM)
	{
		if (getMapPixel(_tank.rc.left - 1, _tank.y) != PIXEL_GROUND)
		{
			runToward(false);
			_tank.x -= moveSpeed();
			if (_tank.x < GETCAM + TANKWIDTH / 2) _tank.x = GETCAM + TANKWIDTH / 2; // 화면 밖으로는 못 나감
			_tank.rc = RectMakeCenter(_tank.x, _tank.y, TANKWIDTH, TANKHEIGHT);
		}
	}

	if (KEYMANAGER->isOnceKeyUp(VK_LEFT) && _tank.state == LEFTRUN)		{ _tank.state = LEFTIDLE;	stateChange(); }
	if (KEYMANAGER->isOnceKeyUp(VK_RIGHT) && _tank.state == RIGHTRUN)	{ _tank.state = RIGHTIDLE;	stateChange(); }

	// 점프
	if (KEYMANAGER->isStayKeyDown(VK_UP) && !_tank.isJump)
	{
		_tank.isJump = true;
		_tank.jumpPower = _im->getStateSlot(1) ? 6.5f : 6.f; // 미탱 보유시 더 높이
	}

	// 파워조절
	if (KEYMANAGER->isStayKeyDown('A')
		&& _tank.currentPower > 10) // 최소 파워값
	{
		_tank.currentPower -= 1;
	}
	if (KEYMANAGER->isStayKeyDown('D')
		&& _tank.currentPower < 100)
	{
		_tank.currentPower += 1;
		if (_tank.currentPower > 100) _tank.currentPower = 100;
	}

	// 발사는 오토파이어(Q)거나 스페이스 누른 상태면
	if ((KEYMANAGER->isToggleKey('Q') || KEYMANAGER->isStayKeyDown(VK_SPACE))
		&& _tank.currentDelay <= 0)
	{
		fire();
	}

	// 각도조절 : W는 위로(80도/100도까지), S는 아래로(10도/170도까지)
	if (KEYMANAGER->isStayKeyDown('W'))
	{
		if (_tank.angle < ANGLE_80)
		{
			_tank.angle += ANGLE_STEP;
			if (_tank.angle > ANGLE_80) _tank.angle = ANGLE_80;
		}
		else if (_tank.angle > ANGLE_100)
		{
			_tank.angle -= ANGLE_STEP;
			if (_tank.angle < ANGLE_100) _tank.angle = ANGLE_100;
		}
	}
	if (KEYMANAGER->isStayKeyDown('S'))
	{
		if (_tank.angle < PI / 2 && _tank.angle > ANGLE_10)
		{
			_tank.angle -= ANGLE_STEP;
			if (_tank.angle < ANGLE_10) _tank.angle = ANGLE_10;
		}
		else if (_tank.angle > PI / 2 && _tank.angle < ANGLE_170)
		{
			_tank.angle += ANGLE_STEP;
			if (_tank.angle > ANGLE_170) _tank.angle = ANGLE_170;
		}
	}

	// 탱크교체 : F1~F3은 모은 탱크로, F4(슈퍼)는 처음 가능해지면 알아서 바뀐다
	static const int TANK_KEY[3] = { VK_F1, VK_F2, VK_F3 };
	for (int t = CANNON; t <= MULTI; ++t)
	{
		if (KEYMANAGER->isOnceKeyDown(TANK_KEY[t]) && _tank.type != t && _im->getStateSlot(t))
			changeTank(static_cast<type>(t));
	}
	if (((KEYMANAGER->isOnceKeyDown(VK_F4) && _tank.type != SUPER) || !_autoChanged) && _im->getStateSlot(3))
	{ // 가능한상태에서(슬롯에 있을때) && 슈퍼가 아닐때 F4를 누르거나 오토체인지가 꺼져있다면
		_autoChanged = true;
		changeTank(SUPER);
	}

	// 템 사용 : 1~4 키 = 사용템 슬롯 (슬롯 값이 곧 _usingItem 번호)
	for (int slot = 0; slot < 4; ++slot)
	{
		usingItemSlot& item = _im->getUsingSlot(slot);
		if (!KEYMANAGER->isOnceKeyDown('1' + slot) || item == EMPTY) continue;
		_usingItem[item] = true;
		_itemDuration[item] = 0;
		_effectFrameX[item] = 0;
		item = EMPTY;
	}
}

void playerManager::runToward(bool right)
{
	const bool facingRight = (_tank.state == RIGHTIDLE || _tank.state == RIGHTRUN || _tank.state == RIGHTATTACK);
	if (facingRight != right)
	{ // 반대를 보고 있었으면 돌아서고 각도도 좌우로 뒤집는다
		_tank.state = right ? RIGHTRUN : LEFTRUN;
		_tank.angle = PI - _tank.angle;
		stateChange();
	}
	else if (_tank.state == (right ? RIGHTIDLE : LEFTIDLE))
	{ // 서 있었으면 달리기로 (공격 모션 중이면 그대로)
		_tank.state = right ? RIGHTRUN : LEFTRUN;
		stateChange();
	}
}

float playerManager::moveSpeed()
{
	return _im->getStateSlot(1) ? 4.5f : 3.f; // 미탱 보유시 빠르게
}

void playerManager::changeTank(type newType)
{
	EFFECTMANAGER->play("change", _tank.x, _tank.y);
	_tank.type = newType;
	if (_tank.state == RIGHTATTACK) _tank.state = RIGHTIDLE; // 공격 모션 중이었으면 대기로
	else if (_tank.state == LEFTATTACK) _tank.state = LEFTIDLE;
	stateChange();
}
