#include "stdafx.h"
#include "playerManager.h"

// 플레이어 관련 값에 따라 인터페이스에 추가해준다
void playerManager::interfaceRender()
{
	// 체력(30% 이하면 빨강) / 파워 / 딜레이 바 : 최대 403px
	const float hpWidth = 403.0f * _tank.currentHP / _tank.maxHP;
	if (_tank.currentHP / _tank.maxHP > 0.3f) FINDIMG("초록바")->render(getMemDC(), GETCAM + 279, 452, 0, 0, hpWidth, 20);
	else FINDIMG("빨강바")->render(getMemDC(), GETCAM + 279, 452, 0, 0, hpWidth, 20); // 빨피는 파워 재활용
	FINDIMG("빨강바")->render(getMemDC(), GETCAM + 279, 475, 0, 0, 403.0f*_tank.currentPower / _tank.maxPower, 20);
	FINDIMG("파랑바")->render(getMemDC(), GETCAM + 279, 497, 0, 0, 403.0f*_tank.currentDelay / _tank.maxDelay, 20);

	// 각도기 : 초록 = 움직일 수 있는 범위, 빨강 = 지금 각도
	const bool aimRight = _tank.angle < PI / 2;
	HPEN pen = CreatePen(PS_SOLID, 1, RGB(0, 150, 0));
	HPEN oldPen = (HPEN)SelectObject(getMemDC(), pen);
	drawAngleLine(aimRight ? ANGLE_10 : ANGLE_100);
	drawAngleLine(aimRight ? ANGLE_80 : ANGLE_170);
	SelectObject(getMemDC(), oldPen);	DeleteObject(pen);

	pen = CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
	oldPen = (HPEN)SelectObject(getMemDC(), pen);
	drawAngleLine(_tank.angle);
	SelectObject(getMemDC(), oldPen);	DeleteObject(pen);

	// 일반공격인지 특수공격인지
	FINDIMG("모드")->render(getMemDC(), GETCAM + (_specialCount == 2 ? 152 : 4), 496);

	// 현재 무슨 탱크인지 (그림 순서는 미사일, 멀티, 캐논, 슈퍼)
	static const int TANK_ICON_FRAME[4] = { 2, 0, 1, 3 }; // [CANNON, MISSILE, MULTI, SUPER]
	FINDIMG("현재탱크")->frameRender(getMemDC(), GETCAM + 200, 422, TANK_ICON_FRAME[_tank.type], 0);

	// 각도 안내
	char str[256];
	SetBkMode(getMemDC(), TRANSPARENT);
	int angle = _tank.angle * 180 / PI;
	if (angle == 9) angle = 10;
	else if (angle == 99) angle = 100;
	else if (angle == 169) angle = 170; // 좀 구질구질하지만 표시 멀쩡하게
	sprintf_s(str, "%d", angle);
	SetTextColor(getMemDC(), RGB(255, 255, 255));
	TextOut(getMemDC(), GETCAM + 82, 476, str, strlen(str));
	SetTextColor(getMemDC(), RGB(0, 150, 0));
	if (aimRight)
	{
		TextOut(getMemDC(), GETCAM + 52, 476, "10", 2);
		TextOut(getMemDC(), GETCAM + 117, 476, "80", 2);
	}
	else
	{
		TextOut(getMemDC(), GETCAM + 52, 476, "170", 3);
		TextOut(getMemDC(), GETCAM + 110, 476, "100", 3);
	}
}

void playerManager::drawAngleLine(float angle)
{ // 각도기 중심(92, 462)에서 반지름 10 ~ 55
	LineMake(getMemDC(), GETCAM + 92 + 10 * cosf(angle), 462 - 10 * sinf(angle),
		GETCAM + 92 + 55 * cosf(angle), 462 - 55 * sinf(angle));
}
