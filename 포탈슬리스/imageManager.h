#pragma once
#include "singletonBase.h"
#include "image.h"
#include <map>

class imageManager : public singletonBase<imageManager>
{
private:
	typedef map<string, image*>				mapImageList;
	typedef map<string, image*>::iterator	mapImageIter;

private:
	mapImageList _mImageList;
	unsigned int _generation = 0;	// 이미지가 지워질 때마다 증가 -> FINDIMG 캐시 무효화
	ULONG_PTR _gdiplusToken = 0;	// PNG를 읽는 GDI+ (init에서 켜고 release에서 끈다)

public:
	imageManager();
	~imageManager();

	HRESULT init();
	void release();

	//단일 이미지
	image* addImage(string strKey, int width, int height);
	image* addImage(string strKey, const char* fileName, int width, int height, bool trans, COLORREF transColor);
	//프레임 이미지
	image* addFrameImage(string strKey, const char* fileName, float x, float y, int width, int height, int frameX, int frameY,
		BOOL trans, COLORREF transColor);

	image* addFrameImage(string strKey, const char* fileName, int width, int height, int frameX, int frameY,
		BOOL trans, COLORREF transColor);


	image* findImage(const string& strKey);
	unsigned int getGeneration() const { return _generation; }

	BOOL deleteImage(string strKey);

	BOOL deleteAll();

	void render(string strKey, HDC hdc);
	void render(string strKey, HDC hdc, int destX, int destY);
	void render(string strKey, HDC hdc, int destX, int destY, int sourX, int sourY, int sourWidth, int sourHeight);

	void loopRender(string strKey, HDC hdc, const LPRECT drawArea, int offSetX, int offSetY);

	void resizedRender(string strKey, HDC hdc, int destX, int destY, int sourWidth, int sourHeight);

};

