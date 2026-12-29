#pragma once
#include "Object.h"
class Obstacle :
	public Object
{
private:
	bool Is_exist;
	bool Left;
	bool m_isColl;
	int Timer;
	int SetframeX;
	float EraseTime;
public:
	bool isTree;
public:
	Obstacle ();
	~Obstacle ();
public:
	void Update ();
	void Render ();
	void Setupbough(float x, float y,bool flip) 
	{
		m_WorldX = x; m_WorldY = y; m_Collider.SetColor_GREEN();
		Is_exist = true;
		isTree = true;
		Left = flip; Timer = 0; SetframeX = 0;
		m_Collider.InitRectType ( x, y, x + 50, y + 13, Collider::COLOR_GREEN );
	}

	void SetTrap ( float left, float top, float right, float bottom )
	{
		Is_exist = false;
		m_WorldX = left; m_WorldY = top;
		m_Collider.InitRectType ( left, top, right, bottom, Collider::COLOR_RED );
	}

	bool IsExist () { return Is_exist; }
	bool IsColl () { return m_isColl; }
	void SetIsColl ( bool isColl ) { m_isColl = isColl; }
};

