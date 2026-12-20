#include "stdafx.h"
#include "bulletManager.h"
#include "playerManager.h"
#include "enemyManager.h"

HRESULT bulletManager::init()
{
	// 폭발 이펙트 (맞춘건데 너무 심심해서 터지는 이펙트 있는걸로다가 넣었습니다)
	EFFECTMANAGER->addEffect("explosion", "image/explosion.bmp", 832, 62, 32, 62, 1.0f, 0.9f, 300);
	_bulletScore = 0;
	_wind = 0.f;
	return S_OK;
}

void bulletManager::release()
{
	releaseAndDeleteAll(_vEBullet);
	releaseAndDeleteAll(_vPBullet);
}

void bulletManager::update()
{
	pBulletCollision();
	eBulletCollision();
	guidedMissile();
	for (enemyBullet* b : _vEBullet)
	{
		b->update();
		b->setWind(_wind); // 바람입력 (다음 틱부터 적용)
	}
	for (playerBullet* b : _vPBullet)
	{
		b->update();
		b->setWind(_wind);
	}
	// 이즈파이어가 꺼진 총알은 지워준다
	releaseAndDeleteIf(_vEBullet, [](enemyBullet* b) { return !b->getIsFire(); });
	releaseAndDeleteIf(_vPBullet, [](playerBullet* b) { return !b->getIsFire(); });
}

void bulletManager::render()
{
	for (enemyBullet* b : _vEBullet) b->render();
	for (playerBullet* b : _vPBullet) b->render();
}

void bulletManager::playerFire(int ID, float x, float y, float angle, float power, float damageCoefficient)
{ // 탄알의 종류, 중점의 x좌표, 중점의 y좌표, 각도, 파워, 데미지계수(탄알의 종류에 지정된 데미지에 곱해짐)
	if (_vPBullet.size() >= BULLETMAX) return;					// 탄알 수 제한보다 벡터사이즈가 크면 리턴
	playerBullet* pbullet = new playerBullet;
	pbullet->init(ID, x, y, angle, power, damageCoefficient);	// 설정값대로 초기화합니다
	_vPBullet.push_back(pbullet);
}

void bulletManager::enemyFire(int ID, float x, float y, int left, float angle)
{
	if (_vEBullet.size() >= BULLETMAX) return;
	enemyBullet* ebullet = new enemyBullet;
	ebullet->init(ID, x, y, left, angle);
	_vEBullet.push_back(ebullet);
}
