#include "stdafx.h"
#include "keyManager.h"


keyManager::keyManager()
{
}


keyManager::~keyManager()
{
}

HRESULT keyManager::init()
{
	_keyUp.reset();
	_keyDown.reset();

	return S_OK;
}

void keyManager::release()
{
}

// 이번에 막 눌렸으면 true (누르고 있는 동안은 한 번만)
bool keyManager::isOnceKeyDown(int key)
{
	if (GetAsyncKeyState(key) & 0x8000)
	{
		if (!_keyDown[key])
		{
			_keyDown.set(key, true);
			return true;
		}
	}
	else _keyDown.set(key, false);

	return false;
}

// 눌렀다가 막 뗐으면 true
bool keyManager::isOnceKeyUp(int key)
{
	if (GetAsyncKeyState(key) & 0x8000) _keyUp.set(key, true);
	else if (_keyUp[key])
	{
		_keyUp.set(key, false);
		return true;
	}

	return false;
}

// 누르고 있으면 true
bool keyManager::isStayKeyDown(int key)
{
	return (GetAsyncKeyState(key) & 0x8000) != 0;
}

// 토글 상태(누를 때마다 켜짐/꺼짐, 프로그램 밖에서 누른 것도 포함)면 true
bool keyManager::isToggleKey(int key)
{
	return (GetKeyState(key) & 0x0001) != 0;
}
