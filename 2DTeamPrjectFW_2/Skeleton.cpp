#include "stdafx.h"
#include "Skeleton.h"


Skeleton::Skeleton()
{
}


Skeleton::~Skeleton()
{
}

void Skeleton::Init(DXSprite sprite)
{
	m_WorldX = PLAYER->GetWorldX();
	m_WorldY = PLAYER->GetWorldY();
	m_Sprite = sprite;
	Radian = rand() % 151 + 30;
	Power = 3+rand()&5;
	MaxCount= rand() % 10+30;
	Count = 0;
	m_Collider.Init(m_WorldX, m_WorldY, 20, 15);
}

void Skeleton::Update()
{
	if (Count < MaxCount)
	{
		Count++;
		m_Sprite.Rotate(Count * 5);
		m_WorldX += cosf(Radian /( PI * 180))*Power;
		m_WorldY-=sinf(Radian / PI * 180)*Power;
	}
	m_Collider.Update();
	UpdateInGameWorld();
	Move();
}

void Skeleton::Render()
{
	CAMERA->WorldToScreen(this);
	m_Sprite.Render(m_ScreenX, m_ScreenY);
}
