#include "stdafx.h"
#include "resultScene.h"
#include "playScene.h"
#include "pixelFont.h"

namespace
{
	const int FOOTER_Y = 482;			// 배경 아래 안내줄(ENTER/R/ESC) 시작 y
	const int PANEL_X = 130, PANEL_Y = 130;	// 랭킹 패널 (540x344)
	const int ROW_Y = 84, ROW_PITCH = 25;	// 패널 안 첫 행 y, 행 간격
	const int ROW_TEXT_OFFSET = 3;		// 행(23px) 안 글자(18px) 위치

	// 패널 안 열 x
	const int COL_RANK = 24, COL_NAME = 92, COL_SCORE_RIGHT = 246;	// 점수는 오른쪽 정렬
	const int COL_LEVEL = 268, COL_TANK = 374, COL_CLEAR = 494, PANEL_RIGHT = 520;

	// 1ST 2ND 3RD 4TH ... 10TH
	string rankLabel(int index)
	{
		static const char* const SUFFIX[] = { "ST", "ND", "RD" };
		return to_string(index + 1) + (index < 3 ? SUFFIX[index] : "TH");
	}

	// 이니셜 입력에 쓰는 키 (씬에 들어올 때 이미 눌려 있던 키는 한 번 흘려보낸다)
	void absorbHeldKeys()
	{
		for (int key = 'A'; key <= 'Z'; ++key) KEYMANAGER->isOnceKeyDown(key);
		const int others[] = { VK_UP, VK_DOWN, VK_LEFT, VK_RIGHT, VK_RETURN, VK_BACK, VK_ESCAPE };
		for (int key : others) KEYMANAGER->isOnceKeyDown(key);
	}
}

resultScene::resultScene(const char* backgroundKey, bool clear)
	: _backgroundKey(backgroundKey), _clear(clear), _background(nullptr), _phase(PHASE_BOARD),
	_score(0), _newRank(-1), _initials{ "AAA" }, _slot(0), _blink(0)
{
}

resultScene::~resultScene()
{
}

HRESULT resultScene::init()
{
	CAMERAMANAGER->setCameraX(0);
	_background = IMAGEMANAGER->findImage(_backgroundKey);
	_score = playScene::getLastScore();
	_blink = 0;
	_slot = 0;

	_ranking.load();
	const int data = playScene::getLastData(); // 난이도*10 + 탱크
	rankEntry entry = { _ranking.getLastName(), _score, data / 10, data % 10, _clear };
	_newRank = _ranking.insert(entry);
	if (_newRank >= 0) _ranking.save(); // 입력 도중 강제 종료돼도 점수는 남도록 먼저 저장 (이니셜은 확정 때 다시 저장)
	_phase = (_newRank >= 0) ? PHASE_ENTRY : PHASE_BOARD;
	strncpy_s(_initials, _ranking.getLastName().c_str(), 3); // 지난번 이니셜에서 시작
	for (int i = 0; i < 3; ++i) if (_initials[i] < 'A' || _initials[i] > 'Z') _initials[i] = 'A';

	absorbHeldKeys();
	return S_OK;
}

void resultScene::release()
{
	if (_phase == PHASE_ENTRY) confirmEntry(); // 입력 도중 창을 닫아도 기록은 남긴다
}

void resultScene::update()
{
	if (GetForegroundWindow() != _hWnd) return; // 다른 창에서 친 키는 무시
	++_blink;

	if (_phase == PHASE_ENTRY)
	{
		entryUpdate();
		return;
	}
	if (KEYMANAGER->isOnceKeyDown(VK_RETURN)) SCENEMANAGER->changeScene("셀렉트씬");	// 타이틀로
	else if (KEYMANAGER->isOnceKeyDown('R')) SCENEMANAGER->changeScene("플레이씬", playScene::getLastData()); // 같은 설정으로 다시
	else if (KEYMANAGER->isOnceKeyDown(VK_ESCAPE)) PostQuitMessage(0);
}

// ↑↓ 글자 바꾸기, ←→ 자리 옮기기, A~Z 바로 입력, ENTER 다음 자리 / 마지막 자리면 등록
void resultScene::entryUpdate()
{
	char& letter = _initials[_slot];
	const int before = _slot;

	if (KEYMANAGER->isOnceKeyDown(VK_UP)) letter = (letter >= 'Z') ? 'A' : letter + 1;
	if (KEYMANAGER->isOnceKeyDown(VK_DOWN)) letter = (letter <= 'A') ? 'Z' : letter - 1;
	for (int key = 'A'; key <= 'Z'; ++key)
	{
		if (!KEYMANAGER->isOnceKeyDown(key)) continue;
		letter = (char)key;
		if (_slot < 2) ++_slot;
		break;
	}
	const bool left = KEYMANAGER->isOnceKeyDown(VK_LEFT);
	const bool back = KEYMANAGER->isOnceKeyDown(VK_BACK); // 둘 다 매 틱 읽어야 누름 상태가 맞게 갱신된다
	if ((left || back) && _slot > 0) --_slot;
	if (KEYMANAGER->isOnceKeyDown(VK_RIGHT) && _slot < 2) ++_slot;
	if (KEYMANAGER->isOnceKeyDown(VK_RETURN))
	{
		if (_slot < 2) ++_slot;
		else confirmEntry();
	}

	if (_slot != before) _blink = 0; // 자리를 옮기면 새 자리가 바로 보이도록
	_ranking.rename(_newRank, _initials);
}

void resultScene::confirmEntry()
{
	_ranking.rename(_newRank, _initials);
	_ranking.setLastName(_initials);
	_ranking.save();
	_phase = PHASE_BOARD;
}

void resultScene::render()
{
	HDC hdc = getMemDC();
	_background->render(hdc);
	// 아래 안내줄만 빼고 어둡게 한 뒤 랭킹 패널을 올린다
	FINDIMG("화면어둡게")->alphaRender(hdc, 0, 0, 0, 0, WINSIZEX, FOOTER_Y, 150);
	FINDIMG("랭킹패널")->render(hdc, PANEL_X, PANEL_Y);

	// 머리줄
	if (_phase == PHASE_ENTRY)
	{
		drawPixelText(hdc, PANEL_X + 26, PANEL_Y + 14, "NEW RECORD!", FONT_GOLD, true);
		const string rank = rankLabel(_newRank);
		drawPixelTextRight(hdc, PANEL_X + PANEL_RIGHT, PANEL_Y + 14, rank.c_str(), FONT_CYAN, true);
		drawPixelTextRight(hdc, PANEL_X + PANEL_RIGHT - pixelTextWidth(rank.c_str(), true) - 8, PANEL_Y + 22, "RANK", FONT_GRAY);
	}
	else
	{
		drawPixelText(hdc, PANEL_X + 26, PANEL_Y + 14, "RANKING", FONT_GOLD, true);
		drawPixelText(hdc, PANEL_X + 196, PANEL_Y + 22, _clear ? "VICTORY" : "GAME OVER", _clear ? FONT_GOLD : FONT_RED);
		const string score = to_string(_score);
		drawPixelTextRight(hdc, PANEL_X + PANEL_RIGHT, PANEL_Y + 14, score.c_str(), FONT_WHITE, true);
		drawPixelTextRight(hdc, PANEL_X + PANEL_RIGHT - pixelTextWidth(score.c_str(), true) - 8, PANEL_Y + 22, "SCORE", FONT_GRAY);
	}

	// 열 제목
	const int headY = PANEL_Y + 58;
	drawPixelText(hdc, PANEL_X + COL_RANK, headY, "RANK", FONT_GRAY);
	drawPixelText(hdc, PANEL_X + COL_NAME, headY, "NAME", FONT_GRAY);
	drawPixelTextRight(hdc, PANEL_X + COL_SCORE_RIGHT, headY, "SCORE", FONT_GRAY);
	drawPixelText(hdc, PANEL_X + COL_LEVEL, headY, "LEVEL", FONT_GRAY);
	drawPixelText(hdc, PANEL_X + COL_TANK, headY, "TANK", FONT_GRAY);
	drawPixelText(hdc, PANEL_X + COL_CLEAR, headY, "*", FONT_GRAY);

	for (int i = 0; i < ranking::MAX_ENTRY; ++i) drawRow(hdc, PANEL_X, PANEL_Y + ROW_Y + ROW_PITCH * i, i);

	if (_newRank == 0) FINDIMG("기록갱신")->render(hdc, 6, PANEL_Y - 6); // 1위 갱신
	if (_phase == PHASE_ENTRY) FINDIMG("이니셜안내")->render(hdc, 0, FOOTER_Y); // ENTER/R/ESC 안내를 가린다
}

void resultScene::drawRow(HDC hdc, int x, int y, int index)
{
	const vector<rankEntry>& entries = _ranking.getEntries();
	const int textY = y + ROW_TEXT_OFFSET;
	const string rank = rankLabel(index);

	if (index >= (int)entries.size()) // 빈 자리
	{
		drawPixelText(hdc, x + COL_RANK, textY, rank.c_str(), FONT_GRAY);
		drawPixelText(hdc, x + COL_NAME, textY, "---", FONT_GRAY);
		drawPixelTextRight(hdc, x + COL_SCORE_RIGHT, textY, "---", FONT_GRAY);
		return;
	}

	const rankEntry& e = entries[index];
	const bool isNew = (index == _newRank);
	if (isNew)
	{	// 이번 기록 줄은 밝기가 오르내리는 띠로 강조
		const int t = _blink % 60;
		FINDIMG("랭킹커서")->alphaRender(hdc, x + 14, y, 50 + 2 * (t < 30 ? t : 60 - t));
	}

	const fontColor main = isNew ? FONT_CYAN : FONT_WHITE;
	const fontColor sub = isNew ? FONT_CYAN : FONT_GRAY;
	drawPixelText(hdc, x + COL_RANK, textY, rank.c_str(), isNew ? FONT_CYAN : (index < 3 ? FONT_GOLD : FONT_WHITE));

	if (isNew && _phase == PHASE_ENTRY)
	{	// 입력 중인 자리는 금색으로 깜빡인다
		const int advance = pixelTextWidth(" ");
		for (int s = 0; s < 3; ++s)
		{
			if (s == _slot && _blink % 30 >= 20) continue;
			const char letter[2] = { _initials[s], '\0' };
			drawPixelText(hdc, x + COL_NAME + advance * s, textY, letter, s == _slot ? FONT_GOLD : FONT_CYAN);
		}
	}
	else drawPixelText(hdc, x + COL_NAME, textY, e.name.c_str(), main);

	drawPixelTextRight(hdc, x + COL_SCORE_RIGHT, textY, to_string(e.score).c_str(), main);
	drawPixelText(hdc, x + COL_LEVEL, textY, ranking::levelName(e.level), sub);
	drawPixelText(hdc, x + COL_TANK, textY, ranking::tankName(e.tank), sub);
	if (e.clear) drawPixelText(hdc, x + COL_CLEAR, textY, "*", FONT_GOLD);
}
