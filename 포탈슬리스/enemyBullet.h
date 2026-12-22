#pragma once
#include "bullets.h"

class enemyBullet :	public bullets
{
private:
	int _frameCountMax;	// 프레임 수 (1이면 한 장짜리 그림)
	bool _lobbed;		// 곡사(중력·바람 영향)인지

public:
	enemyBullet() {};
	~enemyBullet() {};

	// left가 1이면 왼쪽으로 쏜다 (직사·곡사 탄만 해당), angle은 라디안
	virtual HRESULT init(int ID, float x, float y, int left = 0, float angle = 0);
	virtual void release();
	virtual void update();
	virtual void render();
};
