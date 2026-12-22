#include "stdafx.h"
#include "pixelFont.h"

namespace
{
	// 글꼴 그림의 글자 순서 (image/interface/font.png 를 만든 순서와 같아야 한다)
	const char FONT_CHARS[] = " ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.-!?:*";

	int frameOf(char c)
	{
		if (c >= 'a' && c <= 'z') c = c - 'a' + 'A';
		const char* found = strchr(FONT_CHARS, c);
		return (found != nullptr && c != '\0') ? (int)(found - FONT_CHARS) : 0;
	}

	image* fontImage(bool big)
	{
		return big ? FINDIMG("큰글꼴") : FINDIMG("글꼴");
	}
}

int pixelTextWidth(const char* text, bool big)
{
	return (int)strlen(text) * fontImage(big)->getFrameWidth();
}

void drawPixelText(HDC hdc, int x, int y, const char* text, fontColor color, bool big)
{
	image* font = fontImage(big);
	const int advance = font->getFrameWidth();
	for (const char* p = text; *p; ++p, x += advance)
		if (*p != ' ') font->frameRender(hdc, x, y, frameOf(*p), color);
}

void drawPixelTextRight(HDC hdc, int right, int y, const char* text, fontColor color, bool big)
{
	drawPixelText(hdc, right - pixelTextWidth(text, big), y, text, color, big);
}
