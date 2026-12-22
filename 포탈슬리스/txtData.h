#pragma once
#include "singletonBase.h"
#include <vector>
#include <string>

class txtData : public singletonBase<txtData>
{
public:
	txtData() {};
	~txtData() {};

	HRESULT init();
	void release();

	void txtSave(const char* saveFileName, vector<string> vStr);
	string vectorArrayCombine(vector<string> vArray); // 지역 배열 포인터 반환 -> string 반환으로

	vector<string> txtLoad(const char* loadFileName);
	vector<string> charArraySeparation(char charArray[]);
};

