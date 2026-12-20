#pragma once
#include <vector>

// 포인터 벡터 정리용 헬퍼
// (예전엔 "하나 지우고 처음부터 다시 훑기"를 반복해서 지울 게 많을수록 느렸다)

// 조건에 맞는 객체를 release + delete 하고 벡터에서 뺀다. 남은 것들의 순서는 유지된다.
template <typename T, typename Pred>
void releaseAndDeleteIf(std::vector<T*>& v, Pred shouldDelete)
{
	size_t kept = 0;
	for (size_t i = 0; i < v.size(); ++i)
	{
		if (shouldDelete(v[i]))
		{
			v[i]->release();
			delete v[i];
		}
		else v[kept++] = v[i];
	}
	v.resize(kept);
}

// 전부 release + delete 하고 비운다
template <typename T>
void releaseAndDeleteAll(std::vector<T*>& v)
{
	for (T* p : v)
	{
		p->release();
		delete p;
	}
	v.clear();
}
