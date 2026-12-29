#pragma once
#include "Object.h"
class TreasureBox:public Object
{
public:
	TreasureBox();
	~TreasureBox();

	void Init(float x,float y);
	void Update();
	void Render();
private:
	bool IsOpen;
	int OpenCount;
	bool IsUpdate;
};

