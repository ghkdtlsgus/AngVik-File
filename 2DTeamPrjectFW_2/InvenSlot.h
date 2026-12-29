#pragma once
#include "Object.h"
class InvenSlot :public Object
{
public:
	InvenSlot();
	~InvenSlot();

	void Init();
	void Update();
	void Render();
	void Render(float x, float y);
private:
	
public:
	void SetXY(float x, float y) 
	{	 m_ScreenX = x;
		m_ScreenY = y;
	}
};


