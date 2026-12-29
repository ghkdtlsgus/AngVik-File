#include "stdafx.h"
#include "EggItem.h"


EggItem::EggItem()
{
}


EggItem::~EggItem()
{
}

void EggItem::Init(float x, float y)
{
	m_WorldX = x;
	m_WorldY = y;
	m_Sprite = *SPRITEMANAGER->FindSprite("¾Ë");
	m_Collider.Init(x, y, 10, 10);
}

void EggItem::Update()
{
	UpdateInGameWorld();
	Move();
}

void EggItem::Render()
{
	CAMERA->WorldToScreen(this);
	m_Collider.Render();
	m_Sprite.Render(m_ScreenX, m_ScreenY);
}


