#include "stdafx.h"
#include "playerManager.h"

//픽셀 정밀조정용으로 따로 떼냈습니다 (복잡하기도 하고)

void playerManager::stateRender(const RECT& rc)
{
	switch (_tank.type)
	{
	case CANNON:
		switch (_tank.state)
		{
		case RIGHTIDLE:FINDIMG("캐논아이들")->alphaFrameRender(getMemDC(),
			rc.left - 19, rc.top - 68, _tank.frameX, 0, _alphaValue);		break;
		case LEFTIDLE:FINDIMG("캐논아이들")->alphaFrameRender(getMemDC(),
			rc.left - 15, rc.top - 68, _tank.frameX, 1, _alphaValue);		break;
		case RIGHTRUN:FINDIMG("캐논이동")->alphaFrameRender(getMemDC(),
			rc.left - 44, rc.top - 10 , _tank.frameX, 0, _alphaValue);		break;
		case LEFTRUN:FINDIMG("캐논이동")->alphaFrameRender(getMemDC(),
			rc.left - 17, rc.top - 10 , _tank.frameX, 1, _alphaValue);		break;
		case RIGHTATTACK:FINDIMG("캐논공격")->alphaFrameRender(getMemDC(),
			rc.left - 60, rc.top - 35, _tank.frameX, 0, _alphaValue);		break;
		case LEFTATTACK:FINDIMG("캐논공격")->alphaFrameRender(getMemDC(),
			rc.left - 62, rc.top - 35, _tank.frameX, 1, _alphaValue);		break;
		}
		break;
	case MISSILE:
		switch (_tank.state)
		{
		case RIGHTIDLE:FINDIMG("미탱아이들")->alphaFrameRender(getMemDC(),
			rc.left - 27, rc.top - 22, _tank.frameX, 0, _alphaValue);		break;
		case LEFTIDLE:FINDIMG("미탱아이들")->alphaFrameRender(getMemDC(),
			rc.left - 4, rc.top - 22, _tank.frameX, 1, _alphaValue);		break;
		case RIGHTRUN:FINDIMG("미탱이동")->alphaFrameRender(getMemDC(),
			rc.left - 55, rc.top - 22, _tank.frameX, 0, _alphaValue);		break;
		case LEFTRUN:FINDIMG("미탱이동")->alphaFrameRender(getMemDC(),
			rc.left - 47, rc.top - 22, _tank.frameX, 1, _alphaValue);		break;
		case RIGHTATTACK:FINDIMG("미탱공격")->alphaFrameRender(getMemDC(),
			rc.left - 53, rc.top - 47, _tank.frameX, 0, _alphaValue);		break;
		case LEFTATTACK:FINDIMG("미탱공격")->alphaFrameRender(getMemDC(),
			rc.left - 30, rc.top - 47, _tank.frameX, 1, _alphaValue);		break;
		}
		break;
	case MULTI:
		switch (_tank.state)
		{
		case RIGHTIDLE:FINDIMG("멀탱아이들")->alphaFrameRender(getMemDC(),
			rc.left-2, rc.top-10, _tank.frameX, 0, _alphaValue);		break;
		case LEFTIDLE:FINDIMG("멀탱아이들")->alphaFrameRender(getMemDC(),
			rc.left, rc.top-10, _tank.frameX, 1, _alphaValue);			break;
		case RIGHTRUN:FINDIMG("멀탱이동")->alphaFrameRender(getMemDC(),
			rc.left-2, rc.top-5, _tank.frameX, 0, _alphaValue);			break;
		case LEFTRUN:FINDIMG("멀탱이동")->alphaFrameRender(getMemDC(),
			rc.left, rc.top-5, _tank.frameX, 1, _alphaValue);			break;
		case RIGHTATTACK:FINDIMG("멀탱공격")->alphaFrameRender(getMemDC(),
			rc.left - 3, rc.top - 32, _tank.frameX, 0, _alphaValue);	break;
		case LEFTATTACK:FINDIMG("멀탱공격")->alphaFrameRender(getMemDC(),
			rc.left - 2, rc.top - 32, _tank.frameX, 1, _alphaValue);	break;
		}
		break;
	case SUPER:
		switch (_tank.state)
		{
		case RIGHTIDLE:FINDIMG("슈탱아이들")->alphaFrameRender(getMemDC(),
			rc.left+3, rc.top, _tank.frameX, 0, _alphaValue);			break;
		case LEFTIDLE:FINDIMG("슈탱아이들")->alphaFrameRender(getMemDC(),
			rc.left+3, rc.top, _tank.frameX, 1, _alphaValue);			break;
		case RIGHTRUN:FINDIMG("슈탱이동")->alphaFrameRender(getMemDC(),
			rc.left+3, rc.top, _tank.frameX, 0, _alphaValue);			break;
		case LEFTRUN:FINDIMG("슈탱이동")->alphaFrameRender(getMemDC(),
			rc.left+3, rc.top, _tank.frameX, 1, _alphaValue);			break;
		case RIGHTATTACK:FINDIMG("슈탱공격")->alphaFrameRender(getMemDC(),
			rc.left +3 , rc.top - 28, _tank.frameX, 0, _alphaValue);	break;
		case LEFTATTACK:FINDIMG("슈탱공격")->alphaFrameRender(getMemDC(),
			rc.left - 15 , rc.top - 28, _tank.frameX, 1, _alphaValue);	break;
		}
		break;
	} // 후아..
}