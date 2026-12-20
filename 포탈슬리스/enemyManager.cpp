#include "stdafx.h"
#include "enemyManager.h"
#include "bulletManager.h"


HRESULT enemyManager::init()
{
	_isVictory = false;
	_waveSpawned.clear(); // createEnemy가 웨이브 수에 맞춰 채운다
	return S_OK;
}

void enemyManager::release()
{
	releaseAndDeleteAll(_vGEnemy);
	releaseAndDeleteAll(_vFEnemy);
}

void enemyManager::update()
{
	createEnemy();
	enemyUpdate();
	enemyFire();
	test();
}

void enemyManager::render()
{
	for (groundEnemy* e : _vGEnemy) e->render();
	for (flyingEnemy* e : _vFEnemy) e->render();
}

void enemyManager::spawnGround(int ID, float x, float y)
{
	groundEnemy* e = new groundEnemy;
	e->init(ID, x, y);
	_vGEnemy.push_back(e);
}

void enemyManager::spawnFlying(int ID, float x, float y)
{
	flyingEnemy* e = new flyingEnemy;
	e->init(ID, x, y);
	_vFEnemy.push_back(e);
}

void enemyManager::dropItemAt(const RECT& rc)
{
	if (rand() % 3 == 0) _im->dropStateItem((rc.left + rc.right) / 2, (rc.top + rc.bottom) / 2);
}

void enemyManager::enemyUpdate()
{
	CAMERAMANAGER->cameraLockOff();
	const int playerX = (_pm->getRect().left + _pm->getRect().right) / 2;
	for (groundEnemy* e : _vGEnemy)
	{
		e->update();
		CAMERAMANAGER->cameraLockOn(); // 적이 있는거면 카메라잠금
		e->setPlayerX(playerX); // 땅에 있는 놈이면 플레이어 위치를 입력받는다
	}
	// 다 사라진(죽는 연출이 끝난) 적은 33%로 아이템 떨구고 삭제
	releaseAndDeleteIf(_vGEnemy, [this](groundEnemy* e) {
		if (e->getAppear()) return false;
		dropItemAt(e->getRect());
		return true;
	});

	for (flyingEnemy* e : _vFEnemy)
	{
		e->update();
		CAMERAMANAGER->cameraLockOn(); // 적이 있는거면 카메라잠금
	}
	releaseAndDeleteIf(_vFEnemy, [this](flyingEnemy* e) {
		if (e->getAppear()) return false;
		if (e->getID() == 2)
		{ // 보스를 잡았으면 빅토리 (보스는 지우지 않고 남겨둔다)
			_isVictory = true;
			return false;
		}
		dropItemAt(e->getRect());
		return true;
	});
}

void enemyManager::enemyFire()
{
	for (groundEnemy* e : _vGEnemy)
	{
		if (e->getFireReady() == 0) continue;
		e->getFireReady() = 0;
		const RECT& rc = e->getRect();
		switch (e->getID())
		{ // 0은 루돌프포로 1은 산타에리
		case 0: // 얜 그냥 직선으로 쏜다.
			_bm->enemyFire(0, rc.right - e->getLeft() * 37, (rc.top+rc.bottom)/2, e->getLeft(), 0);
			break;
		case 1:
			for (int j = 0; j < 3; j++) // 3발을 포물선으로 쏜다
			{
				_bm->enemyFire(1, rc.right - e->getLeft() * 29, rc.top, e->getLeft(), PI/4.f+ j * PI/10.f);
			}
			break;
		}
	}
	// 아래에서 큰 UFO가 외계인을 소환하면 벡터가 커지므로 인덱스로 돈다
	for (size_t i = 0; i < _vFEnemy.size(); ++i)
	{
		flyingEnemy* e = _vFEnemy[i];
		if (e->getFireReady() == 0) continue;
		--e->getFireReady();
		const RECT rc1 = e->getRect();
		const RECT& rc2 = _pm->getRect();
		const int playerX = (rc2.left + rc2.right) / 2, playerY = (rc2.top + rc2.bottom) / 2;
		const int centerX = (rc1.left + rc1.right) / 2, centerY = (rc1.top + rc1.bottom) / 2;
		switch (e->getID())
		{ // 0은 유에프오 1중보 2보스
		case 0:  // 얘는 플레이어 위치로 쏜다
			_bm->enemyFire(2, centerX, rc1.bottom, 0, getAngle(centerX, centerY, playerX, playerY));
			break;
		case 1: // 사방으로 16발, 세 번에 한 번은 외계인 소환
			++e->getPhase();
			for (int j = 0; j < 16; j++)
			{
				_bm->enemyFire(3, centerX, centerY, 0, 0.4f * j);
			}
			if (e->getPhase() == 3)
			{
				e->getPhase() = 0;
				spawnFlying(0, centerX, rc1.bottom);
			}
			break;
		case 2: // 보스 : 0페이즈는 아무 방향 난사, 나머지는 몸 주변에서 플레이어 조준탄 8발
			if (e->getPhase() == 0)
			{
				_bm->enemyFire(5, centerX, centerY, 0, 0.1f * (rand() % 63));
			}
			if (e->getPhase() != 0)
			{
				for (int j = 0; j < 8; j++)
				{
					int x = rc1.left - 98 + rand() % 225;
					int y = rc1.top - 35 + rand() % 170;
					_bm->enemyFire(4, x, y, 0, getAngle(x, y, playerX, playerY));
				}
			}
			if (e->getFireReady() == 0) ++e->getPhase();
			if (e->getPhase() > 3) e->getPhase() = 0;
			break;
		}
	}
}

void enemyManager::test() // 테스트용 적 소환 치트키 (Debug 빌드에서만)
{
#ifdef _DEBUG
	if (KEYMANAGER->isOnceKeyDown(VK_NUMPAD9)) spawnFlying(2, GETCAM + 400, -170);
	if (KEYMANAGER->isOnceKeyDown(VK_NUMPAD3))
	{
		spawnGround(0, GETCAM + 400, 170);
		spawnGround(1, GETCAM + 500, 170);
	}
#endif
}
