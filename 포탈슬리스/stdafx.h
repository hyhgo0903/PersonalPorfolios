#pragma once


#include "targetver.h"
#define WIN32_LEAN_AND_MEAN             // 거의 사용되지 않는 내용을 Windows 헤더에서 제외합니다.
// Windows 헤더 파일
#include <windows.h>
#include <iostream>
// C 런타임 헤더 파일입니다.
#include <stdlib.h>
#include <malloc.h>
#include <memory.h>
#include <tchar.h>

//==============  매니저들 =============
#include "commonMacroFunction.h"
#include "randomFunction.h"
#include "keyManager.h"
#include "imageManager.h"
#include "timeManager.h"
#include "interpolation.h"
#include "effectManager.h"
#include "sceneManager.h"
#include "cameraManager.h"
#include "utils.h"
#include "txtData.h"
#include "vectorUtil.h"

using namespace std;
using namespace TFIVE_UTIL;

//==================================
// ## 디파인 문 ## 20.11.12 ##
//==================================

#define WINNAME (LPTSTR)(TEXT("포탈슬리스"))
#define WINSTARTX 50		//윈도우 시작좌표 X지점
#define WINSTARTY 50		//윈도우 시작좌표 Y지점
#define WINSIZEX 800		//윈도우 가로크기
#define WINSIZEY 527		//윈도우 세로크기
#define MAPSIZEX 5295
#define MAPSIZEY 527
#define WINSTYLE WS_CAPTION | WS_SYSMENU



#define RND randomFunction::getSingleton()
#define KEYMANAGER keyManager::getSingleton()
#define IMAGEMANAGER imageManager::getSingleton()
#define TIMEMANAGER timeManager::getSingleton()
#define EFFECTMANAGER effectManager::getSingleton()
#define SCENEMANAGER sceneManager::getSingleton()
#define CAMERAMANAGER cameraManager::getSingleton()
#define TXTDATA txtData::getSingleton()

#define GETCAM cameraManager::getSingleton()->getCameraX() // 사용빈도는 많은데 너무 길어서
// 이미지 찾기. 호출 위치마다 static 캐시를 두어 처음 한 번만 map을 찾고 이후엔 포인터를 바로 쓴다.
// 이미지가 지워지면(deleteImage/deleteAll) 세대 번호가 바뀌어 다시 찾고, 못 찾은 결과(nullptr)는 캐시하지 않는다.
// 키는 문자열 리터럴만 넣을 것 (변수를 넣으면 처음 찾은 이미지가 계속 쓰인다).
#define FINDIMG(key) ([]() -> image* {									\
	static image* s_img = nullptr;										\
	static unsigned int s_gen = 0;										\
	imageManager* im = imageManager::getSingleton();					\
	if (!s_img || s_gen != im->getGeneration())							\
	{																	\
		s_img = im->findImage(key);										\
		s_gen = im->getGeneration();									\
	}																	\
	return s_img; }())


#define SAFE_DELETE(p) {if(p) {delete(p); (p)=NULL;}}
#define SAFE_RELEASE(p) {if(p) {(p)->release();}} // 포인터는 비우지 않음 -> 뒤의 SAFE_DELETE가 실제로 delete

//==================================
// ## extern ## 20.11.16 ##
//==================================

extern HINSTANCE	_hInstance;
extern HWND			_hWnd;
extern POINT		_ptMouse;