#pragma once
#include "bullets.h"

class playerBullet : public bullets
{
	float _angle;
	int _hits;		// 남은 타격 횟수 (0이 되면 사라짐)
	bool _chase;	// 쫓아가고 있는지
	RECT _targetRc; // 쫓는 대상 (조준 표시를 그려줌)

public:
	playerBullet() {};
	~playerBullet() {};

	virtual HRESULT init(int ID, float x, float y, float angle
		, float power, float damageCoefficient);
	virtual void release();
	virtual void update();
	virtual void render();
	int& getHits() { return _hits; }
	bool& getChase() { return _chase; }
	void setTargetRc(const RECT& rc) { _targetRc = rc; }
	void setXSpd(float xSpd) { _xSpd = xSpd; }
	void setYSpd(float ySpd) { _ySpd = ySpd; }

};
