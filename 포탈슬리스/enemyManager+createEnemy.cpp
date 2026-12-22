#include "stdafx.h"
#include "enemyManager.h"
#include "bulletManager.h"
// 적 등장 표 : 카메라가 어디까지 오면 어떤 적이 어디에 나오는지
// ##############################################################
// ID표				0			1				2
// groundEnemy : 루돌프포로	산타에리
// flyingEnemy : 외계인		큰UFO(화면락)	솔데로카(화면락)
// ##############################################################

namespace
{
	struct spawnInfo
	{
		bool flying;		// 비행 적인지 (아니면 지상)
		int ID;
		int x, y;
		bool fromCamera;	// x를 카메라 위치 기준으로 셀지
		int randomX;		// 0이 아니면 x에 0 ~ randomX-1 을 더한다
	};
	struct spawnWave
	{
		int cameraX;		// 카메라가 이 값을 넘으면 등장 (한 번만)
		vector<spawnInfo> enemies;
	};

	const int BOSS_CAMERA_X = MAPSIZEX - WINSIZEX - 5; // 맵 끝

	// 같은 틱에 여러 웨이브가 조건을 만족하면 위에서부터 나온다
	const spawnWave WAVES[] =
	{
		{ 3700, { // 중간보스
			{ true, 1, 3950, -121 }, { true, 1, 4250, -121 } } },
		{ BOSS_CAMERA_X, { // 보스
			{ true, 2, 400, -121, true } } },
		{ 500, { // 산타3
			{ false, 1, 1330, 200 }, { false, 1, 1360, 200 }, { false, 1, 1390, 200 } } },
		{ 1100, { // 루돌2산타1
			{ false, 0, WINSIZEX + 30, 300, true }, { false, 0, WINSIZEX + 60, 300, true },
			{ false, 1, 1580, -100 } } },
		{ 1900, { // 루돌2산타1외계인1
			{ false, 0, 2730, 300 }, { false, 0, 1870, 300 }, { false, 1, 2462, -100 },
			{ true, 0, 2300, -100 } } },
		{ 3200, { // 외계인만 5
			{ true, 0, 3300, -100, false, 500 }, { true, 0, 3300, -100, false, 500 },
			{ true, 0, 3300, -100, false, 500 }, { true, 0, 3300, -100, false, 500 },
			{ true, 0, 3300, -100, false, 500 } } },
		{ 2600, { // 루돌2산타2외계인2
			{ false, 1, 3420, 100 }, { false, 1, 3420, 177 }, { false, 0, 3420, 300 },
			{ false, 0, 2580, 300 }, { true, 0, 2900, -100 }, { true, 0, 3200, -200 } } },
	};
	const int WAVE_COUNT = sizeof(WAVES) / sizeof(WAVES[0]);
}

void enemyManager::createEnemy()
{
	if (_waveSpawned.size() != WAVE_COUNT) _waveSpawned.assign(WAVE_COUNT, false);

	for (int w = 0; w < WAVE_COUNT; ++w)
	{
		if (_waveSpawned[w] || GETCAM <= WAVES[w].cameraX) continue;
		_waveSpawned[w] = true; // 한번만 나오도록 불값을 켜줌
		for (const spawnInfo& s : WAVES[w].enemies)
		{
			float x = static_cast<float>(s.x);
			if (s.fromCamera) x += GETCAM;
			if (s.randomX > 0) x += rand() % s.randomX;
			if (s.flying) spawnFlying(s.ID, x, s.y);
			else spawnGround(s.ID, x, s.y);
		}
	}
}
