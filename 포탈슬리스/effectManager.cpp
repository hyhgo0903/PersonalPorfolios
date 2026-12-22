#include "stdafx.h"
#include "effectManager.h"
#include "effect.h"

effectManager::effectManager()
{
}


effectManager::~effectManager()
{

}

HRESULT effectManager::init()
{

	return S_OK;
}

void effectManager::release()
{
	for (effectPool& pool : _pools) releaseAndDeleteAll(pool.effects);
	_pools.clear();
}

void effectManager::update()
{
	for (effectPool& pool : _pools)
		for (effect* e : pool.effects) e->update();
}

void effectManager::render()
{
	for (effectPool& pool : _pools)
		for (effect* e : pool.effects) e->render();
}

effectManager::effectPool* effectManager::findPool(const string& effectName)
{
	for (effectPool& pool : _pools)
	{
		if (pool.name == effectName) return &pool;
	}
	return nullptr;
}

void effectManager::addEffect(string effectName, const char* imageName, int imageWidth, int imageHeight, int effectWidth, int effectHeight, int fps, float elapsedTime, int buffer)
{
	// 이미 등록된 이펙트면 무시 (플레이씬을 다시 시작할 때 중복 등록 방지)
	if (findPool(effectName)) return;

	image* img = IMAGEMANAGER->findImage(imageName);
	if (!img) img = IMAGEMANAGER->addImage(imageName, imageName, imageWidth, imageHeight, true, RGB(255, 0, 255));

	effectPool pool;
	pool.name = effectName;
	for (int i = 0; i < buffer; i++)
	{
		effect* e = new effect;
		e->init(img, effectWidth, effectHeight, fps, elapsedTime);
		pool.effects.push_back(e);
	}
	_pools.push_back(pool);
}


void effectManager::play(const string& effectName, int x, int y)
{
	effectPool* pool = findPool(effectName);
	if (!pool) return;

	for (effect* e : pool->effects)
	{
		if (e->getIsRunning()) continue;
		e->startEffect(x, y); // 쉬고 있는 첫 번째 것
		return;
	}
}
