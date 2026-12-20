#include "stdafx.h"
#include "selectScene.h"

selectScene::selectScene()
{
}

selectScene::~selectScene()
{
}


HRESULT selectScene::init()
{
	CAMERAMANAGER->setCameraX(0);
	_manualPop = _selectPhase = _selected = false;
	_data = 0;
	_cursor[0] = 0; _cursor[1] = -1;
	return S_OK;
}

void selectScene::release()
{
}

void selectScene::update()
{
	if (KEYMANAGER->isOnceKeyDown(VK_ESCAPE))
	{ // 한 단계씩 뒤로 (매뉴얼 닫기 -> 탱크선택에서 난이도로 -> 난이도에서 메인으로 -> 메인에서 종료)
		if (_manualPop) _manualPop = false;
		else if (_selectPhase && _selected) { _selected = false; _cursor[0] = _data / 10; _cursor[1] = -1; }
		else if (_selectPhase) { _selectPhase = false; _cursor[0] = 0; }
		else PostQuitMessage(0);
		return;
	}
	if (KEYMANAGER->isOnceKeyDown(VK_DOWN) && !_manualPop && !_selectPhase && _cursor[0] < 2)
	{	++_cursor[0];	} // 메인페이즈에서 아래버튼을 누르면		
	if (KEYMANAGER->isOnceKeyDown(VK_UP) && !_manualPop && !_selectPhase && _cursor[0] > 0)
	{	--_cursor[0];	} // 메인페이즈에서 위버튼 누르면
	if (KEYMANAGER->isOnceKeyDown(VK_RIGHT) && _selectPhase)
	{ // 셀렉트 페이즈에서 좌우
		if (!_selected && _cursor[0] < 2) ++_cursor[0];
		if (_selected && _cursor[1] < 2) ++_cursor[1];
	} // 셀렉트 페이즈에서 오른쪽 버튼을 누르면		
	if (KEYMANAGER->isOnceKeyDown(VK_LEFT) && _selectPhase)
	{
		if (!_selected && _cursor[0] > 0) --_cursor[0];
		if (_selected && _cursor[1] > 0) --_cursor[1];
	} // 셀렉트 페이즈에서에서 왼쪽버튼 누르면
	if (KEYMANAGER->isOnceKeyDown(VK_RETURN))
	{
		if (!_manualPop && !_selectPhase && _cursor[0] == 0) _selectPhase = true;
		//선택페이즈로
		else if (!_manualPop && !_selectPhase && _cursor[0] == 1) _manualPop = true;
		// 매뉴얼키기
		else if (_manualPop) _manualPop = false; // 매뉴얼 끄기
		else if (!_manualPop && !_selectPhase && _cursor[0] == 2) PostQuitMessage(0); // 종료

		// 난이도 선택은 10의 자리로 저장(쉬움0,보통10,하드20)
		else if (_selectPhase && !_selected)
		{_selected = true;	_data = 10 * _cursor[0]; _cursor[1] = 0;}
		// 초기탱크는 1의 자리로 저장(+0,+1,+2) 씬체인지
		// 예를들어 하드난이도, 캐논탱을 고르면 _data는 20+0으로 저장
		else if (_selectPhase && _selected)
		{
			SCENEMANAGER->changeScene("플레이씬", _data + _cursor[1]);
		}
	}


}

void selectScene::render()
{
	// 커서 위치별 선택 상자 좌표
	static const int MAIN_BOX_Y[3] = { 186, 275, 364 };		// 게임시작 / 매뉴얼 / 종료
	static const int DIFFICULTY_BOX_X[3] = { 8, 275, 535 };	// 쉬움 / 보통 / 어려움
	static const int TANK_BOX_X[3] = { 7, 280, 547 };		// 캐논 / 미사일 / 멀티

	if (!_selectPhase)
	{
		FINDIMG("메인씬")->render(getMemDC());
		FINDIMG("초기선택박스")->render(getMemDC(), 575, MAIN_BOX_Y[_cursor[0]]);
	}
	if (_manualPop)	FINDIMG("매뉴얼")->render(getMemDC());
	if (_selectPhase)
	{
		FINDIMG("셀렉트씬")->render(getMemDC());
		FINDIMG("난이도선택박스")->render(getMemDC(), DIFFICULTY_BOX_X[_cursor[0]], 80);
		if (_cursor[1] >= 0) FINDIMG("탱크선택박스")->render(getMemDC(), TANK_BOX_X[_cursor[1]], 336);
	}
}