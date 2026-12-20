#pragma once
#include "singletonBase.h"
#include <vector>
#include <string>

class effect;

// 이펙트 풀 : 이름마다 effect를 미리 만들어 두고, play하면 쉬고 있는 걸 골라 재생한다
class effectManager : public singletonBase<effectManager>
{
private:
	struct effectPool
	{
		string name;
		vector<effect*> effects;
	};
	vector<effectPool> _pools; // 등록한 순서대로 갱신하고 그린다

	effectPool* findPool(const string& effectName);

public:
	effectManager();
	~effectManager();

	HRESULT init();
	void release();
	void update();
	void render();

	// 같은 이름이 이미 있으면 무시. elapsedTime은 update 한 번(한 틱)에 애니메이션이 진행하는 양
	void addEffect(string effectName, const char* imageName, int imageWidth, int imageHeight,
		int effectWidth, int effectHeight, int fps, float elapsedTime, int buffer);

	void play(const string& effectName, int x, int y);
};
