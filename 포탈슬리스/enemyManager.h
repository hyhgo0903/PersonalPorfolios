#pragma once
#include "gameNode.h"
#include <vector>
#include "groundEnemy.h"
#include "flyingEnemy.h"
#include "itemManager.h" // 에너미(벡터) 지우면서 아이템 드랍함수 호출하기 위해
#include "playerManager.h" // 플레이어 위치 갖고와서 그에따른 액션 부여하기 위해(지상유닛)

class bulletManager;

class enemyManager : public gameNode
{
private:
	vector<groundEnemy*> _vGEnemy;
	vector<flyingEnemy*> _vFEnemy;

	bulletManager* _bm;
	itemManager* _im;
	playerManager* _pm;
	vector<bool> _waveSpawned; // 웨이브(적 등장 묶음)마다 이미 나왔는지
	bool _isVictory; // 보스판정을 여기서 하는게 쉬우므로..
	// 보스 피가 0이하가 되면 이게 켜지고 플레이씬에서 씬전환

	void spawnGround(int ID, float x, float y);
	void spawnFlying(int ID, float x, float y);
	void dropItemAt(const RECT& rc); // 죽은 자리에 33% 확률로 상태템

public:
	enemyManager() {};
	~enemyManager() {};

	virtual HRESULT init();
	virtual void release();
	virtual void update();
	virtual void render();

	void enemyUpdate();
	void createEnemy();
	void enemyFire();

	const vector<groundEnemy*>& getVGEnemy() const { return _vGEnemy; }
	const vector<flyingEnemy*>& getVFEnemy() const { return _vFEnemy; }
	bool getIsVictory() { return _isVictory; }
	
	void test();	

	void setBmMemoryAddressLink(bulletManager* bm) { _bm = bm; }
	void setImMemoryAddressLink(itemManager* im) { _im = im; }
	void setPmMemoryAddressLink(playerManager* pm) { _pm = pm; }
};
