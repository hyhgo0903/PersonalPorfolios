#pragma once

// 아케이드풍 픽셀 글꼴 ("글꼴" 14x18, "큰글꼴" 21x27 한 칸)
// 쓸 수 있는 글자 : 공백 A-Z 0-9 . - ! ? : *(별). 소문자는 대문자로, 나머지는 공백으로 그린다.
enum fontColor { FONT_GOLD, FONT_WHITE, FONT_CYAN, FONT_RED, FONT_GRAY };

int pixelTextWidth(const char* text, bool big = false);
void drawPixelText(HDC hdc, int x, int y, const char* text, fontColor color, bool big = false);
// x가 오른쪽 끝
void drawPixelTextRight(HDC hdc, int right, int y, const char* text, fontColor color, bool big = false);
