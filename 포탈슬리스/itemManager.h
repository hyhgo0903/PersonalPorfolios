#pragma once
#include "gameNode.h"
#include <vector>
#include "droppedItem.h"

class playerManager; // 이건 상호참조위한 전방선언. 헤더는 cpp파일에 추가돼있음

enum usingItemSlot
{
	DOUBLEFIRE, POWERUP, SHIELD, REPAIR, EMPTY
};

#define HELI_INTERVAL 600	// 카메라가 이만큼 갈 때마다 보급 헬기가 한 번 온다

class itemManager : public gameNode
{
private:
	RECT _heliRC; // 상태아이템을 드롭하는 헬기위치(하나만 운용)
	RECT _prevHeliRC; // 직전 틱의 _heliRC (렌더 보간용)
	bool _heliAppear; // 헬기가 등장한 상태인지
	bool _heliUp;		// 헬기가 내려올만큼 내려왔는지
	bool _heliArr[MAPSIZEX / HELI_INTERVAL]; // 구간마다 헬기가 등장했는지
	int _heliRegenCount;
	float _wind;
	
	usingItemSlot _usingSlot[4];	// 사용템 슬롯 (1~4 키)
	bool _stateSlot[4];				// 상태템 보유 여부 (0 캐논, 1 미사일, 2 멀티, 3 슈퍼 = 셋 다 모으면)

	vector<droppedItem*> _vDroppedItem; // 필드의 아이템

	//이하는 참조를 위해
	playerManager* _pm;
	int _itemScore;

	void collectStateItem(int type);			// 상태템을 먹었을 때
	void playEffectOnPlayer(const char* name);	// 플레이어 위치에 이펙트

public:
	itemManager();
	~itemManager();

	virtual HRESULT init();	//초기화 전용 함수
	virtual void release();	//메모리 해제 함수
	virtual void update();	//연산 전용
	virtual void render();	//그리기 전용

	void generateUsingItem(); // 호출 받으면 사용아이템을 드랍한다
	void heliMove();		// 헬기가 최하점에 도달하면 아이템드랍
	void dropUsingItem();
	void dropStateItem(float x, float y); // 호출 받으면 상태아이템을 만든다
	void itemUpdate();
	void getItem(int x);
	void slotRender();

	int getScore() { return _itemScore; }
	void setWind(float wind) { _wind = wind; }

	void test();

	void setPmMemoryAddressLink(playerManager* pm) { _pm = pm; }
	
	bool getStateSlot(int x) { return _stateSlot[x]; } // 보기만 할거니까 참조자 없이 쓰자
	usingItemSlot& getUsingSlot(int x) {	return _usingSlot[x];	} // 비워줘야하니까 참조자 포함해서..
	const vector<droppedItem*>& getVDroppedItem() const { return _vDroppedItem; }
	const RECT& getRect() const { return _heliRC; }
};
