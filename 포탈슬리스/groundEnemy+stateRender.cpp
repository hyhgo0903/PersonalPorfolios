#include "stdafx.h"
#include "groundEnemy.h"

void groundEnemy::stateRender(const RECT& rc)
{	
	if (_ID == 0 && _left > 0)
	{//_width = 37; _height = 46;
		switch (_state)
		{
		case IDLE:FINDIMG("적1대기")->alphaFrameRender(getMemDC(), rc.left, rc.top - 2, _frameX, 1, _alphaValue);	break;
		case WALK:FINDIMG("적1이동")->alphaFrameRender(getMemDC(), rc.left, rc.top - 3, _frameX, 1, _alphaValue);	break;
		case ATTACK:FINDIMG("적1공격")->alphaFrameRender(getMemDC(), rc.left - 49, rc.top, _frameX, 1, _alphaValue); break;
		}
	}
	else if (_ID == 0 && _left < 1)
	{
		switch (_state)
		{
		case IDLE:FINDIMG("적1대기")->alphaFrameRender(getMemDC(), rc.left, rc.top - 2, _frameX, 0, _alphaValue);	break;
		case WALK:FINDIMG("적1이동")->alphaFrameRender(getMemDC(), rc.left, rc.top - 3, _frameX, 0, _alphaValue);	break;
		case ATTACK:FINDIMG("적1공격")->alphaFrameRender(getMemDC(), rc.left - 5, rc.top, _frameX, 0, _alphaValue); break;
		}
	}
	else if (_ID == 1 && _left > 0)
	{
		//_width = 29; _height = 38;
		switch (_state)
		{
		case IDLE:FINDIMG("적2대기")->alphaFrameRender(getMemDC(), rc.left, rc.top, _frameX, 1, _alphaValue);	break;
		case WALK:FINDIMG("적2이동")->alphaFrameRender(getMemDC(), rc.left-5, rc.top-4, _frameX, 1, _alphaValue);	break;
		case ATTACK:FINDIMG("적2공격")->alphaFrameRender(getMemDC(), rc.left-25, rc.top-3, _frameX, 1, _alphaValue); break;
		}
	}
	else if (_ID == 1 && _left < 1)
	{
		switch (_state)
		{
		case IDLE:FINDIMG("적2대기")->alphaFrameRender(getMemDC(), rc.left, rc.top, _frameX, 0, _alphaValue);	break;
		case WALK:FINDIMG("적2이동")->alphaFrameRender(getMemDC(), rc.left-2, rc.top-4, _frameX, 0, _alphaValue);	break;
		case ATTACK:FINDIMG("적2공격")->alphaFrameRender(getMemDC(), rc.left-3, rc.top-3, _frameX, 0, _alphaValue); break;
		}
	}
}

