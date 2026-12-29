#pragma once
#include "Object.h"
class Skeleton:public Object
{
public:
	Skeleton();
	~Skeleton();

	void Init(DXSprite sprite);
	void Update();
	void Render();
private:
	int Radian;
	int Power;
	int Count;
	int MaxCount;
public:
	void SetCount(int count, int maxcount,int radian) { Count = count;
	MaxCount = maxcount;
	Radian = radian;
	}
};

