#include "stdafx.h"
#include "playScene.h"

int playScene::_lastData = 0;

playScene::playScene()
	: _pm(nullptr), _um(nullptr), _im(nullptr), _bm(nullptr), _em(nullptr) // 한 판도 안 하고 종료해도 release가 안전하도록
{
}


playScene::~playScene()
{
}

HRESULT playScene::init(int data)
{
	CAMERAMANAGER->setCameraX(0);
	srand(time(NULL));
	_goCount = _goFrameX = _idleTime = _scoreSum = 0;
	_showKeyHint = true;
	_data = _lastData = data;
	_paused = false;
	_pauseCursor = 0;
	_wind = 0.f;
	_pm = new playerManager;	_pm->init(data);
	_um = new UIManager;		_um->init();
	_im = new itemManager;		_im->init();
	_bm = new bulletManager;	_bm->init();
	_em = new enemyManager;		_em->init(); // 매니저 혹사
	_pm->setImMemoryAddressLink(_im); // im의 함수로 아이템슬롯 상태 받아오기. 사용시 아이템 비우기. - 상호참조
	_pm->setBmMemoryAddressLink(_bm); // bm의 함수로 발사시키기 위해(pm의 각종 인자를 매개변수로 입력) - 상호참조
	_em->setBmMemoryAddressLink(_bm); // bm의 함수로 발사시키기 위해(em의 각종 인자를 매개변수로 입력) - 상호참조
	_em->setImMemoryAddressLink(_im); // im의 함수로 에너미의 위치에 아이템 드랍 함수를 쓰기 위해 - 단방향 참조
	_em->setPmMemoryAddressLink(_pm); // pm의 함수로 player위치를 감지하고 그에따라 공격방향 설정 - 단방향 참조
	_im->setPmMemoryAddressLink(_pm); // pm의 함수로 플레이어 rect값 받아오고 아이템 획득(충돌) 처리 - 상호참조
	_bm->setPmMemoryAddressLink(_pm); // pm의 함수로 rect값을 받아오고 충돌처리 - 상호참조
	_bm->setEmMemoryAddressLink(_em); // em의 함수로 rect값을 받아오고 충돌처리 - 상호참조

	return S_OK;
}

HRESULT playScene::init()
{
	// 어차피 위의걸로 이닛함	
	return S_OK;
}


void playScene::release()
{
	if (_pm) { _pm->release();  SAFE_RELEASE(_pm);	SAFE_DELETE(_pm);}
	if (_um) { _um->release();  SAFE_RELEASE(_um);	SAFE_DELETE(_um); }
	if (_im) { _im->release();  SAFE_RELEASE(_im);	SAFE_DELETE(_im); }
	if (_bm) { _bm->release();  SAFE_RELEASE(_bm);	SAFE_DELETE(_bm); }
	if (_em) { _em->release();  SAFE_RELEASE(_em);	SAFE_DELETE(_em); }
}

void playScene::update()
{
	// _pm, _um 등등이 nullptr가 아닐때만 연산하도록
	if (_pm == nullptr || _um == nullptr || _im == nullptr || _bm == nullptr || _em == nullptr) return;
	// 일시정지 : ESC/P로 열고, 다른 창을 보고 있으면 자동으로 멈춘다
	// (키 입력을 GetAsyncKeyState로 읽어서, 멈추지 않으면 다른 창에서 친 키로 탱크가 움직인다)
	if (!_paused && (KEYMANAGER->isOnceKeyDown(VK_ESCAPE) || KEYMANAGER->isOnceKeyDown('P') || GetForegroundWindow() != _hWnd))
	{
		_paused = true;
		_pauseCursor = 0;
		return;
	}
	if (_paused)
	{
		pauseUpdate();
		return;
	}
	// 점수는 로직에서 계산해야 saveRecord가 항상 최신 값을 저장한다
	_scoreSum = _bm->getScore() + 20 * _im->getScore(); // 아이템점수와 총알점수를 더합니다
	if (_scoreSum > 999) _scoreSum = 999;
	if (_pm->getIsGameOver())
	{
		saveRecord();
		SCENEMANAGER->changeScene("게임오버씬");
		return; // 연산을 멈춰줘야 안 터지더라..
	}
	if (_em->getIsVictory())
	{
		saveRecord();
		SCENEMANAGER->changeScene("승리씬");
		return;
	}
	if (!(CAMERAMANAGER->getCameraLock()) && _goCount < 6) ++_goCount;
	if (_goCount >= 6)
	{ // 재촉하는거프레임 올려주기
		_goCount = 0;
		++_goFrameX;
		if (_goFrameX >= 16) _goFrameX = 0;
	}
	if (_idleTime < 1000) ++_idleTime;
	else _idleTime = 601; // 1000이면 601로 바꿔준다(어차피 600보다 크기때문에 재촉은 여전히 한다)
	if (CAMERAMANAGER->getCameraLock() || _pm->getRect().right >= GETCAM + WINSIZEX / 2 + 23) _idleTime = 0;
	_bm->setWind(_um->getWind());
	_im->setWind(_um->getWind()); // 바람값은 참조안하고 넣어주려고 여기서 갱신해줌
	if (KEYMANAGER->isOnceKeyDown('H')) _showKeyHint = !_showKeyHint; // 조작키 안내 켜기/끄기
	_pm->update();
	_um->update();
	_im->update();
	_bm->update();
	_em->update();
}

void playScene::render()
{
	if (_pm == nullptr || _um == nullptr || _im == nullptr || _bm == nullptr || _em == nullptr) return;
	if (_paused) TIMEMANAGER->setInterpolationAlpha(1.0f); // 멈춘 동안은 현재 위치 그대로
	FINDIMG("맵")->render(getMemDC(), GETCAM, 0, GETCAM,0,WINSIZEX,WINSIZEY);
		if (KEYMANAGER->isToggleKey(VK_TAB))
	{
		FINDIMG("맵픽셀")->render(getMemDC(), GETCAM, 0, GETCAM, 0, WINSIZEX, WINSIZEY);
		TIMEMANAGER->render(getMemDC()); // 맵픽셀 위에 그려야 보임
	}
	_um->render();
	_im->render();
	_em->render();
	_pm->render();
	_bm->render();
	interfaceRender();
	// 조작키 안내 : 인터페이스 위에 반투명으로 (마젠타는 투명색)
	if (_showKeyHint)
	{
		FINDIMG("키안내")->alphaRender(getMemDC(), GETCAM, 399, 110); // 보일 듯 말 듯
		// W/S는 각도기처럼 조준 방향에 따라 게이지 중심(x=92) 기준으로 좌우 대칭 이동
		const bool left = _pm->isAimingLeft();
		FINDIMG("각도키W")->alphaRender(getMemDC(), GETCAM + (left ? 82 : 84), 399 + 12, 110);
		FINDIMG("각도키S")->alphaRender(getMemDC(), GETCAM + (left ? 34 : 132), 399 + 42, 110);
	}
	if (_paused) pauseRender();
	
}



void playScene::saveRecord() 
{	// 씬 넘어가기전 기록을 파일로 저장하는 함수
	char temp[128];	ZeroMemory(temp, sizeof(temp));
	vector<string> vStr;
	// 파일이 없으면 0,0으로 초기화해서 만듦
	if (_waccess_s(L"./기록.txt", 0) != 0)
	{ // 기록파일이 없으면 기록.txt를 만들어준다
		vStr.push_back(itoa(0, temp, 10));
		vStr.push_back(itoa(0, temp, 10));
		TXTDATA->txtSave("기록.txt", vStr);
	}
	vStr.clear();
	// 파일의 값들을 벡터에 저장
	vStr = TXTDATA->txtLoad("기록.txt"); 
	_highScore = atoi(vStr[1].c_str());
	vStr.clear();
	vStr.push_back(itoa(_scoreSum, temp, 10)); // 스코어를 첫 요소로 넣음
	// 스코어가 최고기록보다 높으면 두번쨰요소를(최고기록)을 스코어로 넣음
	if (_scoreSum > _highScore)	vStr.push_back(itoa(_scoreSum, temp, 10));
	// 아니면 그냥 원래있던 최고기록을 다시 넣음
	else vStr.push_back(itoa(_highScore, temp, 10));
	TXTDATA->txtSave("기록.txt", vStr); // 최종적으로 저장
}

void playScene::pauseUpdate()
{
	if (GetForegroundWindow() != _hWnd) return; // 다른 창을 보는 중에는 입력 무시

	if (KEYMANAGER->isOnceKeyDown(VK_ESCAPE) || KEYMANAGER->isOnceKeyDown('P'))
	{
		_paused = false;
		return;
	}
	if (KEYMANAGER->isOnceKeyDown(VK_UP) && _pauseCursor > 0) --_pauseCursor;
	if (KEYMANAGER->isOnceKeyDown(VK_DOWN) && _pauseCursor < 3) ++_pauseCursor;
	if (!KEYMANAGER->isOnceKeyDown(VK_RETURN)) return;

	switch (_pauseCursor)
	{
	case 0: _paused = false;						break; // 계속하기
	case 1: { int data = _data; release(); init(data); } break; // 같은 설정으로 처음부터
	case 2: SCENEMANAGER->changeScene("셀렉트씬");	break; // 타이틀로
	case 3: PostQuitMessage(0);						break; // 게임 종료
	}
}

void playScene::pauseRender()
{
	FINDIMG("화면어둡게")->alphaRender(getMemDC(), GETCAM, 0, 150);
	FINDIMG("일시정지")->render(getMemDC(), GETCAM + 240, 110);
	// 패널 안 항목 i의 위치 : y = 78 + 40 * i (GenUi.PausePanel 과 맞춤)
	FINDIMG("메뉴커서")->alphaRender(getMemDC(), GETCAM + 260, 110 + 78 + 40 * _pauseCursor, 60);
}
