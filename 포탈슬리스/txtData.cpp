#include "stdafx.h"
#include "txtData.h"

HRESULT txtData::init()
{
	return S_OK;
}

void txtData::release()
{
}

void txtData::txtSave(const char* saveFileName, vector<string> vStr)
{
	HANDLE file;
	DWORD write;

	char str[128];

	strncpy_s(str, 128, vectorArrayCombine(vStr).c_str(), 126);

	file = CreateFile(saveFileName, GENERIC_WRITE, NULL, NULL,
		CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	WriteFile(file, str, (DWORD)strlen(str), &write, NULL); // 버퍼 전체(128)가 아니라 실제 문자열만 저장

	CloseHandle(file);
}

string txtData::vectorArrayCombine(vector<string> vArray)
{
	char str[128];
	ZeroMemory(str, sizeof(str));

	//스페이스 쉽 X 좌표 100
	//스페이스 쉽 Y 좌표 330
	//스페이스 쉽 현재 체력 80
	//스페이스 쉽 최대 체력 100

	for (int i = 0; i < vArray.size(); ++i)
	{
		strncat_s(str, 128, vArray[i].c_str(), 126);
		if (i + 1 < vArray.size()) strcat_s(str, ",");
		//100, 330, 80, 100
	}

	return string(str);
}

vector<string> txtData::txtLoad(const char* loadFileName)
{
	HANDLE file;
	DWORD read;

	char str[128] = {}; // 0으로 채워둬야 짧은 파일도 문자열 끝이 생김

	file = CreateFile(loadFileName, GENERIC_READ, NULL, NULL,
		OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

	ReadFile(file, str, 127, &read, NULL); // 마지막 1바이트는 항상 '\0'

	CloseHandle(file);
	
	return charArraySeparation(str);
}

vector<string> txtData::charArraySeparation(char charArray[])
{
	vector<string> vArray;

	char* temp;
	const char* separator = ",";
	char* token;

	token = strtok_s(charArray, separator, &temp);

	vArray.push_back(token);

	while (NULL != (token = strtok_s(NULL, separator, &temp)))
	{
		vArray.push_back(token);
	}
	//스페이스 쉽 X 좌표 100
	//스페이스 쉽 Y 좌표 330
	//스페이스 쉽 현재 체력 80
	//스페이스 쉽 최대 체력 100
	return vArray;
}

