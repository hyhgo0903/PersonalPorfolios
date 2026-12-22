#include "stdafx.h"
#include "bulletManager.h"
#include "playerManager.h"
#include "enemyManager.h"

void bulletManager::hitEnemy(playerBullet* bullet, enemy* target)
{
	if (target->getAlpha() < 255) return; // 사라지는 중인건 안때린다
	RECT temp;
	// duration 0 이상 조건은 음수일땐 안 맞도록 하기 위해서(4발탄 자체 쿨타임)
	if (!IntersectRect(&temp, &target->getRect(), &bullet->getRect()) || bullet->getDuration() < 0) return;

	--bullet->getHits();			// 0이되면 isfire가 꺼지게 돼 있음
	bullet->getDuration() = -3;		// (4발탄) 터진후 자체 쿨을 부여(0.05초간 안터짐)
	target->dealDamage(bullet->getDamage());
	EFFECTMANAGER->play("explosion", temp.left, temp.top - 31); // 임팩트있는 이펙트
	++_bulletScore;
}

void bulletManager::pBulletCollision()
{ // 내 포탄이 적(포문돌림)에게 맞았다 : 비행 -> 지상 순서로 검사
	for (playerBullet* bullet : _vPBullet)
	{
		for (flyingEnemy* e : _em->getVFEnemy()) hitEnemy(bullet, e);
		for (groundEnemy* e : _em->getVGEnemy()) hitEnemy(bullet, e);
	}
}

void bulletManager::eBulletCollision()
{ // 적포탄에 맞았다
	RECT temp;
	for (enemyBullet* bullet : _vEBullet)
	{
		if (!IntersectRect(&temp, &_pm->getRect(), &bullet->getRect())) continue;

		bullet->getIsFire() = false;
		if (!_pm->getIsInvincible()) // 무적상태였으면 데미지 무시하고 파이어만 꺼줍니다
		{
			_pm->dealDamage(bullet->getDamage());
			EFFECTMANAGER->play("explosion", temp.left, temp.top - 31);
			_pm->setIsBlink();
		}
		break; // 플레이어는 한번에 하나씩만 맞는다
	}
}

bool bulletManager::chaseEnemy(playerBullet* bullet, enemy* target)
{
	if (target->getAlpha() < 255) return false; // 사라지는 중인건(죽는 애니메이션 중) 안쫓는다
	const RECT& rc1 = bullet->getRect();
	const RECT& rc2 = target->getRect();
	const int x1 = (rc1.left + rc1.right) / 2, y1 = (rc1.top + rc1.bottom) / 2;
	const int x2 = (rc2.left + rc2.right) / 2, y2 = (rc2.top + rc2.bottom) / 2;
	if (getDistance(x1, y1, x2, y2) >= 120) return false; // 120 거리 안에 있어야 쫓는다

	const float angle = getAngle(x1, y1, x2, y2);
	bullet->getChase() = true; // 추적중임을 켜줌
	bullet->setXSpd(8 * cosf(angle));
	bullet->setYSpd(8 * -sinf(angle));
	bullet->setTargetRc(rc2);	// 쫓는 대상에 조준 표시
	return true;
}

void bulletManager::guidedMissile()
{
	for (playerBullet* bullet : _vPBullet)
	{
		// 유도탄 종류(미탱특수 3, 슈탱특수 7)가 아니거나 막 쏜 참이면 패스
		if ((bullet->getID() != 3 && bullet->getID() != 7) || bullet->getDuration() < 10) continue;
		bullet->getChase() = false; // 아무도 못 찾으면 false로 남는다

		bool found = false;
		for (flyingEnemy* e : _em->getVFEnemy())
		{
			if (chaseEnemy(bullet, e)) { found = true; break; }
		}
		if (found) continue;
		for (groundEnemy* e : _em->getVGEnemy())
		{
			if (chaseEnemy(bullet, e)) break;
		}
	}
}
