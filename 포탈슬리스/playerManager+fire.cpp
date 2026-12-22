#include "stdafx.h"
#include "playerManager.h"
#include "itemManager.h"
#include "bulletManager.h"


void playerManager::fire()
{
	_tank.currentDelay = _tank.maxDelay; // 딜레이는 최대로	
	const bool right = (_tank.state == RIGHTATTACK || _tank.state == RIGHTRUN || _tank.state == RIGHTIDLE);
	_tank.state = right ? RIGHTATTACK : LEFTATTACK; // 상태조정
	stateChange();

	// 세 번에 한 번은 특수탄. ID = 2 * 탱크종류 + (특수면 1)
	int ID; // 포탄의종류
	if (_specialCount < 2)
	{ // 0캐논기본, 2미사일기본, 4멀티기본, 6슈탱기본
		ID = 2 * _tank.type;
		_specialCount++;
	}
	else
	{ // 1캐논특수, 3미사일특수, 5멀티특수, 7슈탱특수
		ID = 2 * _tank.type + 1;
		_specialCount = 0;
	}

	const float x = _tank.rc.left + (right ? TANKWIDTH : 0); // 포구 쪽에서
	const float y = _tank.rc.top;
	const float power = 3.f + 0.08f * _tank.currentPower;
	if (ID < 4) // 이러면 한발
	{
		_bm->playerFire(ID, x, y, _tank.angle, power, _damageCoefficient);
	}
	else if (ID == 4 || ID == 6) // 이러면 세발 (각도 ±10도)
	{
		for (int i = 0; i < 3; i++)
		{
			_bm->playerFire(ID, x, y, _tank.angle - 0.175 + 0.175*i, power, _damageCoefficient);
		}
	}
	else // 이러면 9발 (각도 3방향 × 파워 3단계)
	{
		for (int i = 0; i < 3; i++)
		{
			for (int j = 0; j < 3; j++)
			{
				_bm->playerFire(ID, x, y, _tank.angle - 0.175 + 0.175*i,
					3.f + 0.08f * (_tank.currentPower - 10 + 10 * j), _damageCoefficient);
			}
		}
	}
}
