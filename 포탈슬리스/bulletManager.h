#pragma once
#include "gameNode.h"
#include <vector>
#include "playerBullet.h"
#include "enemyBullet.h"

class playerManager;
class enemyManager;
class enemy;
#define BULLETMAX 1000 // 이 이상이면 더이상 객체를 만들지 않음

class bulletManager : public gameNode
{
private:
	vector<enemyBullet*> _vEBullet;
	vector<playerBullet*> _vPBullet;

	int _bulletScore;
	float _wind;

	playerManager*	_pm;
	enemyManager*	_em;

	void hitEnemy(playerBullet* bullet, enemy* target);		// 내 포탄이 적에게 맞았으면 데미지/이펙트/점수
	bool chaseEnemy(playerBullet* bullet, enemy* target);	// 유도탄 : 가까우면 그 적 쪽으로 꺾는다

public:
	bulletManager() {};
	~bulletManager() {};

	virtual HRESULT init();
	virtual void release();
	virtual void update();
	virtual void render();

	void playerFire(int ID, float x, float y, float angle
		, float power, float damageCoefficient);
	void enemyFire(int ID, float x, float y, int left, float angle);
	
	void pBulletCollision();
	void eBulletCollision();
	void guidedMissile();

	void setPmMemoryAddressLink(playerManager* pm) { _pm = pm; }
	void setEmMemoryAddressLink(enemyManager* em) { _em = em; }

	int getScore() { return _bulletScore; }
	void setWind(float wind) { _wind = wind; }

	const vector<enemyBullet*>& getVEBullet() const { return _vEBullet; }
	const vector<playerBullet*>& getVPBullet() const { return _vPBullet; }
};
