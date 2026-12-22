#include "stdafx.h"
#include "image.h"

#include <objidl.h>
#include <gdiplus.h>

#pragma comment(lib, "msimg32.lib")

namespace
{
	// 그림 파일(PNG 등)을 읽어 화면 호환 비트맵으로 만든다 (GDI+는 imageManager::init에서 켠다)
	// 예전 LoadImage처럼 요청한 크기가 파일과 다르면 그 크기로 늘린다
	HBITMAP loadBitmapFile(HDC hdc, const char* fileName, int width, int height)
	{
		wchar_t widePath[MAX_PATH];
		if (MultiByteToWideChar(CP_ACP, 0, fileName, -1, widePath, MAX_PATH) == 0) return NULL;

		HBITMAP decoded = NULL;
		int fileWidth = 0, fileHeight = 0;
		{
			Gdiplus::Bitmap source(widePath);
			if (source.GetLastStatus() != Gdiplus::Ok) return NULL;
			if (source.GetHBITMAP(Gdiplus::Color(0, 0, 0), &decoded) != Gdiplus::Ok) return NULL;
			fileWidth = (int)source.GetWidth();
			fileHeight = (int)source.GetHeight();
		}

		if (fileWidth != width || fileHeight != height)
		{	// 크기가 다르면 LoadImage와 같은 방식(CopyImage)으로 늘린다
			HBITMAP scaled = (HBITMAP)CopyImage(decoded, IMAGE_BITMAP, width, height, LR_COPYDELETEORG);
			if (scaled == NULL)
			{
				DeleteObject(decoded);
				return NULL;
			}
			decoded = scaled;
		}

		HBITMAP result = CreateCompatibleBitmap(hdc, width, height);
		if (result == NULL)
		{
			DeleteObject(decoded);
			return NULL;
		}
		HDC srcDC = CreateCompatibleDC(hdc);
		HDC dstDC = CreateCompatibleDC(hdc);
		HGDIOBJ oldSrc = SelectObject(srcDC, decoded);
		HGDIOBJ oldDst = SelectObject(dstDC, result);
		BitBlt(dstDC, 0, 0, width, height, srcDC, 0, 0, SRCCOPY);
		SelectObject(srcDC, oldSrc);
		SelectObject(dstDC, oldDst);
		DeleteDC(srcDC);
		DeleteDC(dstDC);
		DeleteObject(decoded);
		return result;
	}
}

image::image()
	: _imageInfo(NULL),
	_fileName(NULL),
	_trans(false),
	_transColor(RGB(0,0,0)),
	_blendImage(NULL)
{
}


image::~image()
{
}

HRESULT image::setup(HDC hdc, HBITMAP bitmap, int width, int height, int blendWidth, int blendHeight)
{
	_imageInfo = new IMAGE_INFO;
	_imageInfo->hMemDC = CreateCompatibleDC(hdc);
	_imageInfo->hBit = bitmap;
	_imageInfo->hOBit = (HBITMAP)SelectObject(_imageInfo->hMemDC, _imageInfo->hBit);
	_imageInfo->width = width;
	_imageInfo->height = height;

	//알파블렌드 설정
	_blendFunc.BlendFlags = 0;
	_blendFunc.AlphaFormat = 0;
	_blendFunc.BlendOp = AC_SRC_OVER;

	// 알파블렌드할 때 바탕을 잠깐 옮겨 둘 버퍼
	_blendImage = new IMAGE_INFO;
	_blendImage->loadType = LOAD_EMPTY;
	_blendImage->hMemDC = CreateCompatibleDC(hdc);
	_blendImage->hBit = (HBITMAP)CreateCompatibleBitmap(hdc, blendWidth, blendHeight);
	_blendImage->hOBit = (HBITMAP)SelectObject(_blendImage->hMemDC, _blendImage->hBit);
	_blendImage->width = blendWidth;
	_blendImage->height = blendHeight;

	if (_imageInfo->hBit == NULL)
	{
		release();
		return E_FAIL;
	}
	return S_OK;
}

// 빈 비트맵 (백버퍼 등)
HRESULT image::init(int width, int height)
{
	if (_imageInfo != NULL) release();

	HDC hdc = GetDC(_hWnd);
	HRESULT result = setup(hdc, CreateCompatibleBitmap(hdc, width, height), width, height, WINSIZEX, WINSIZEY);
	ReleaseDC(_hWnd, hdc);
	return result;
}

HRESULT image::loadFile(const char* fileName, int width, int height, int frameX, int frameY,
	BOOL trans, COLORREF transColor)
{
	if (_imageInfo != NULL) release();

	HDC hdc = GetDC(_hWnd);
	HBITMAP bitmap = loadBitmapFile(hdc, fileName, width, height);
	HRESULT result = setup(hdc, bitmap, width, height, width, height);
	ReleaseDC(_hWnd, hdc);
	if (FAILED(result)) return result;

	_imageInfo->loadType = LOAD_FILE;
	if (frameX > 0)
	{
		_imageInfo->frameWidth = width / frameX;
		_imageInfo->frameHeight = height / frameY;
		_imageInfo->maxFrameX = frameX - 1;
		_imageInfo->maxFrameY = frameY - 1;
	}

	size_t len = strlen(fileName);
	_fileName = new CHAR[len + 1];
	strcpy_s(_fileName, len + 1, fileName);

	_trans = trans;				//특정 칼라값을 날릴지 여부
	_transColor = transColor;	//그 날릴 칼라값
	return S_OK;
}

HRESULT image::init(const char * fileName, int width, int height, BOOL trans, COLORREF transColor)
{
	return loadFile(fileName, width, height, 0, 0, trans, transColor);
}

HRESULT image::init(const char * fileName, float x, float y, int width, int height, int frameX, int frameY, BOOL trans, COLORREF transColor)
{
	HRESULT result = loadFile(fileName, width, height, frameX, frameY, trans, transColor);
	if (FAILED(result)) return result;
	_imageInfo->x = x - (width / 2);	// 중점 기준
	_imageInfo->y = y - (height / 2);
	return S_OK;
}

HRESULT image::init(const char * fileName, int width, int height, int frameX, int frameY, BOOL trans, COLORREF transColor)
{
	return loadFile(fileName, width, height, frameX, frameY, trans, transColor);
}

void image::release()
{
	if (_imageInfo)
	{
		SelectObject(_imageInfo->hMemDC, _imageInfo->hOBit);
		DeleteObject(_imageInfo->hBit);
		DeleteDC(_imageInfo->hMemDC);

		SelectObject(_blendImage->hMemDC, _blendImage->hOBit);
		DeleteObject(_blendImage->hBit);
		DeleteDC(_blendImage->hMemDC);

		SAFE_DELETE(_imageInfo);
		delete[] _fileName;	// new CHAR[] 로 만들었으니 delete[]
		_fileName = NULL;
		SAFE_DELETE(_blendImage);

		_trans = false;
		_transColor = RGB(0, 0, 0);
	}

}

void image::setTransColor(BOOL trans, COLORREF transColor)
{
	_trans = trans;				//특정 칼라값을 날릴지 여부
	_transColor = transColor;	//그 날릴 칼라값
}

void image::blit(HDC hdc, int destX, int destY, int width, int height, int sourX, int sourY)
{
	if (_trans)
	{ // 투명색(_transColor)은 빼고 복사
		GdiTransparentBlt(hdc, destX, destY, width, height,
			_imageInfo->hMemDC, sourX, sourY, width, height, _transColor);
	}
	else
	{ // DC영역 간의 고속복사, 변형없이
		BitBlt(hdc, destX, destY, width, height, _imageInfo->hMemDC, sourX, sourY, SRCCOPY);
	}
}

void image::alphaBlit(HDC hdc, int destX, int destY, int width, int height, int sourX, int sourY, BYTE alpha)
{
	_blendFunc.SourceConstantAlpha = alpha; // 투명도 0 ~ 255

	if (_trans)
	{ // 바탕을 임시 버퍼로 옮기고 -> 그 위에 투명색 빼고 그린 다음 -> 통째로 반투명하게 덮는다
		BitBlt(_blendImage->hMemDC, 0, 0, width, height, hdc, destX, destY, SRCCOPY);
		GdiTransparentBlt(_blendImage->hMemDC, 0, 0, width, height,
			_imageInfo->hMemDC, sourX, sourY, width, height, _transColor);
		AlphaBlend(hdc, destX, destY, width, height, _blendImage->hMemDC, 0, 0, width, height, _blendFunc);
	}
	else
	{
		AlphaBlend(hdc, destX, destY, width, height, _imageInfo->hMemDC, sourX, sourY, width, height, _blendFunc);
	}
}

void image::render(HDC hdc)
{
	blit(hdc, 0, 0, _imageInfo->width, _imageInfo->height, 0, 0);
}

//렌더함수(뿌릴DC, left, top)
void image::render(HDC hdc, int destX, int destY)
{
	blit(hdc, destX, destY, _imageInfo->width, _imageInfo->height, 0, 0);
}

void image::render(HDC hdc, int destX, int destY, int sourX, int sourY, int sourWidth, int sourHeight)
{
	blit(hdc, destX, destY, sourWidth, sourHeight, sourX, sourY);
}

void image::frameRender(HDC hdc, int destX, int destY)
{
	blit(hdc, destX, destY, _imageInfo->frameWidth, _imageInfo->frameHeight,
		_imageInfo->currentFrameX * _imageInfo->frameWidth,
		_imageInfo->currentFrameY * _imageInfo->frameHeight);
}

void image::frameRender(HDC hdc, int destX, int destY, int currentFrameX, int currentFrameY)
{
	_imageInfo->currentFrameX = currentFrameX;
	_imageInfo->currentFrameY = currentFrameY;
	frameRender(hdc, destX, destY);
}

void image::alphaRender(HDC hdc, BYTE alpha)
{
	alphaBlit(hdc, _imageInfo->x, _imageInfo->y, _imageInfo->width, _imageInfo->height, 0, 0, alpha);
}

void image::alphaRender(HDC hdc, int destX, int destY, BYTE alpha)
{
	alphaBlit(hdc, destX, destY, _imageInfo->width, _imageInfo->height, 0, 0, alpha);
}

void image::alphaRender(HDC hdc, int destX, int destY, int sourX, int sourY, int sourWidth, int sourHeight, BYTE alpha)
{
	alphaBlit(hdc, destX, destY, sourWidth, sourHeight, sourX, sourY, alpha);
}

// 활용예: 적, 탱크, 떨어진 아이템처럼 사라지거나 깜빡이는 애니메이션
void image::alphaFrameRender(HDC hdc, int destX, int destY, BYTE alpha)
{
	alphaBlit(hdc, destX, destY, _imageInfo->frameWidth, _imageInfo->frameHeight,
		_imageInfo->currentFrameX * _imageInfo->frameWidth,
		_imageInfo->currentFrameY * _imageInfo->frameHeight, alpha);
}

void image::alphaFrameRender(HDC hdc, int destX, int destY, int currentFrameX, int currentFrameY, BYTE alpha)
{
	_imageInfo->currentFrameX = currentFrameX;
	_imageInfo->currentFrameY = currentFrameY;
	alphaFrameRender(hdc, destX, destY, alpha);
}

//애니메이션 렌더용 함수
void image::aniRender(HDC hdc, int destX, int destY, animation * ani)
{
	render(hdc, destX, destY, ani->getFramePos().x, ani->getFramePos().y,
		ani->getFrameWidth(), ani->getFrameHeight());
}

void image::loopRender(HDC hdc, const LPRECT drawArea, int offSetX, int offSetY)
{
	if (offSetX < 0) offSetX = _imageInfo->width + (offSetX % _imageInfo->width);
	if (offSetY < 0) offSetY = _imageInfo->height + (offSetY % _imageInfo->height);

	//범위를 구하자
	int sourWidth;
	int sourHeight;

	RECT rcDest;
	RECT rcSour;

	int drawAreaX = drawArea->left;					
	int drawAreaY = drawArea->top;
	int drawAreaW = drawArea->right - drawAreaX;
	int drawAreaH = drawArea->bottom - drawAreaY;

	for (int y = 0; y < drawAreaH; y += sourHeight)
	{
		//그려와야할 영역만큼을 구해줌
		rcSour.top = (y + offSetY) % _imageInfo->height;
		rcSour.bottom = _imageInfo->height;

		//그려올 영역 구해줌
		sourHeight = rcSour.bottom - rcSour.top;

		//다시 뿌려야할 영역을 세팅해서 렌더로 뿌릴 예정임.
		if (y + sourHeight > drawAreaH)
		{
			rcSour.bottom -= (y + sourHeight) - drawAreaH;
			sourHeight = rcSour.bottom - rcSour.top;
		}

		rcDest.top = y + drawAreaY;
		rcDest.bottom = rcDest.top + sourHeight;

		for (int x = 0; x < drawAreaW; x += sourWidth)
		{
			//그려와야할 영역만큼을 구해줌
			rcSour.left = (x + offSetX) % _imageInfo->width;
			rcSour.right = _imageInfo->width;

			sourWidth = rcSour.right - rcSour.left;

			if (x + sourWidth > drawAreaW)
			{
				rcSour.right -= (x + sourWidth) - drawAreaW;
				sourWidth = rcSour.right - rcSour.left;
			}

			rcDest.left = x + drawAreaX;
			rcDest.right = rcDest.left + sourWidth;

			render(hdc, rcDest.left, rcDest.top,
				rcSour.left, rcSour.top,
				rcSour.right - rcSour.left,
				rcSour.bottom - rcSour.top);
		}
	}
}

void image::resizedRender(HDC hdc, int destX, int destY, int sourWidth, int sourHeight)
{ // 크기를 바꿔서 (원본 전체를 sourWidth x sourHeight 로)
	if (_trans)
	{ // 투명이랑 크기조정을 같이 해준다
		TransparentBlt(hdc, destX, destY, sourWidth, sourHeight,
			_imageInfo->hMemDC, 0, 0, _imageInfo->width, _imageInfo->height, _transColor);
	}
	else
	{ // 크기조정만
		StretchBlt(hdc, destX, destY, sourWidth, sourHeight,
			_imageInfo->hMemDC, 0, 0, _imageInfo->width, _imageInfo->height, SRCCOPY);
	}
}
