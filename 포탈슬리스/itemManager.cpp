#include "stdafx.h"
#include "itemManager.h"
#include "playerManager.h"
// 아이템 드랍 헬기관리, 드랍된아이템 벡터로 관리 등등의 기능
itemManager::itemManager()
{
}

itemManager::~itemManager()
{
}

HRESULT itemManager::init()
{
	// 아이템 획득 이펙트 (이름, 시트 파일, 시트 크기, 프레임 크기, fps, 틱당 진행량, 미리 만들어 둘 개수)
	EFFECTMANAGER->addEffect("spdup", "image/effectspeedup.bmp", 900, 29, 45, 29, 1.0f, 0.3f, 20);
	EFFECTMANAGER->addEffect("powup", "image/effectpowerup.bmp", 980, 29, 49, 29, 1.0f, 0.3f, 20);
	EFFECTMANAGER->addEffect("deldown", "image/effectdelaydown.bmp", 900, 29, 45, 29, 1.0f, 0.3f, 20);
	EFFECTMANAGER->addEffect("scoreup", "image/effectscore.bmp", 900, 29, 45, 29, 1.0f, 0.3f, 20);

	_itemScore = 0;
	_wind = 0.f;
	_heliRegenCount = 0;
	_heliRC = {0,0,0,0};
	_prevHeliRC = _heliRC;
	_heliAppear = _heliUp = false;
	for (bool& appeared : _heliArr) appeared = false;
	for (int i = 0; i < 4; i++)
	{
		_usingSlot[i] = EMPTY; // 초기 아이템 상태
		_stateSlot[i] = false;
	}

	return S_OK;
}

void itemManager::release()
{
	releaseAndDeleteAll(_vDroppedItem);
}

void itemManager::update()
{
	heliMove();
	test();
	for (int i = 0; i < MAPSIZEX / HELI_INTERVAL; i++)
	{
		if (GETCAM > HELI_INTERVAL * i && !_heliArr[i])
		{ // 구간마다 불값켜주고(앞으로 더 안나옴) 젠
			_heliArr[i] = true;
			generateUsingItem();
		}
	}
	if (GETCAM > MAPSIZEX - WINSIZEX - 5) // 맵끝 도달하면(보스전) 일정 시간마다 젠됨
	{
		if (_heliRegenCount < 480) _heliRegenCount++;
		else
		{
			_heliRegenCount = 0;
			_heliArr[0] = false;
		}
	}
	
	itemUpdate();
	if (_stateSlot[0] && _stateSlot[1] && _stateSlot[2]) _stateSlot[3] = true; // 셋 다 모으면 슈퍼탱크
}

void itemManager::render()
{
	if (_heliAppear)
	{
		RECT heliRc = renderRect(_prevHeliRC, _heliRC);
		FINDIMG("헬기")->render(getMemDC(), heliRc.left, heliRc.bottom - 52);
		if (KEYMANAGER->isToggleKey(VK_TAB))
		{
			Rectangle(getMemDC(), heliRc);
		}
	}
	
	for (droppedItem* item : _vDroppedItem) item->render();
	slotRender();
}

void itemManager::generateUsingItem()
{ // 헬기위치 지정하고 등장하게 하는 함수
	if (_heliAppear) return;
	_heliAppear = true;
	_heliRC = RectMake(GETCAM + 300 + rand() % 200, 0,90,0);
	_prevHeliRC = _heliRC; // 새로 등장 -> 보간 없이 그 자리에서 시작
}

void itemManager::heliMove()
{ // 위 함수랑 연동됨. 헬기등장하면 최하점가고 아이템떨구고 다시 올리는 함수
	_prevHeliRC = _heliRC; // 렌더 보간용
	if (!_heliAppear) return;
	_heliRC.left += -2 + rand() % 5; // 흔들리는 효과
	_heliRC.right = _heliRC.left + 90;
	if (_heliUp)
	{
		_heliRC.bottom -= 1; // 탑은 0으로 고정되었고 바텀만 내려감(미니맵에 그려주기 위해..)
		if (_heliRC.bottom <= 0)
		{
			_heliAppear = false;
			_heliUp = false;
		}
	}
	else
	{
		_heliRC.bottom += 1;
		if (_heliRC.bottom >= 52) // 최하점에 도달했으면
		{
			dropUsingItem();
			_heliUp = true;
		}
	}	
}

void itemManager::dropUsingItem()
{ // 사용템을 떨구라고 전해라
	droppedItem* item = new droppedItem;
	item->init(false,(_heliRC.left+_heliRC.right)/2,_heliRC.bottom);
	_vDroppedItem.push_back(item);
}

void itemManager::dropStateItem(float x, float y)
{ // 상태템을 떨구라고 전해라 x,y좌표에..
	droppedItem* item = new droppedItem;
	item->init(true, x, y);
	_vDroppedItem.push_back(item);
}

void itemManager::itemUpdate()
{
	for (droppedItem* item : _vDroppedItem)
	{
		item->update();
		item->getXSpd() = 2.f* _wind; // 스피드를 바람값으로 맞춰주기
		RECT temp;
		if (!IntersectRect(&temp, &_pm->getRect(), &item->getRect())) continue;

		item->getDisappear() = true;
		if (item->getItemType() == -1) getItem(rand() % 4);	// 상자를 먹은거면 랜덤을 굴린다
		else collectStateItem(item->getItemType());
	}
	// 디스어피어 켜져있으면 삭제(먹었거나 화면밖 or 지속시간 끝)
	releaseAndDeleteIf(_vDroppedItem, [](droppedItem* item) { return item->getDisappear(); });
}

void itemManager::collectStateItem(int type)
{
	if (_stateSlot[type])
	{ // 이미 있는 거면 점수로
		++_itemScore;
		playEffectOnPlayer("scoreup");
	}
	else
	{ // 처음 먹을때면 우하하하팡파레(까진 아니고 pow up, spd up, delay down)
		static const char* const FIRST_EFFECT[3] = { "powup", "spdup", "deldown" };
		playEffectOnPlayer(FIRST_EFFECT[type]);
	}
	_stateSlot[type] = true;
}

void itemManager::playEffectOnPlayer(const char* name)
{
	EFFECTMANAGER->play(name, _pm->getRect().left + 23, _pm->getRect().top + 23);
}

void itemManager::getItem(int x)
{ // x : 0 더블파이어, 1 파워업, 2 쉴드, 3 리페어 (usingItemSlot 값과 같다)
	for (usingItemSlot& slot : _usingSlot)
	{
		if (slot != EMPTY) continue;
		slot = static_cast<usingItemSlot>(x); // 빈칸에 넣는다
		return;
	}
	// 꽉 찼으면 안 받고 점수로
	++_itemScore;
	playEffectOnPlayer("scoreup");
}

void itemManager::slotRender()
{
	// 상태창 렌더링
	for (int i = 0; i < 4; i++)
	{
		if (_stateSlot[i])
		{
			FINDIMG("상태템슬롯")->frameRender(getMemDC(), GETCAM + 479 + 39 * i, 415, i, 0);
		}
	}
	// 사용템창 렌더링
	for (int i = 0; i < 4; i++)
	{
		if (_usingSlot[i] == EMPTY) continue;
		FINDIMG("사용템슬롯")->frameRender(getMemDC(), GETCAM+254 + 34 * i, 415 , _usingSlot[i], 0);
	} // 이넘을 숫자변수(framex)으로 썼음
}

void itemManager::test() // 테스트용 아이템 만들기 치트키 (Debug 빌드에서만)
{
#ifdef _DEBUG
	if (KEYMANAGER->isOnceKeyDown(VK_NUMPAD7))
	{
		if (_heliAppear) return;
		_heliAppear = true;
		_heliRC = RectMake(GETCAM + 150, 0, 90, 0);
		_prevHeliRC = _heliRC;
	}
	if (KEYMANAGER->isOnceKeyDown(VK_NUMPAD8)) dropStateItem(GETCAM + 150, 300);
#endif
}
