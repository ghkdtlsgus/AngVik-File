#include "stdafx.h"
#include "InvenSlot.h"

InvenSlot::InvenSlot()
{
}

InvenSlot::~InvenSlot()
{
}

void InvenSlot::Init()
{
	m_Width = 100;
	m_Height = 50;
	m_Sprite = SPRITEMANAGER->InsertSpriteData("Ãª¹è°æ");
}

void InvenSlot::Update()
{
}

void InvenSlot::Render()
{
}

void InvenSlot::Render(float x, float y)
{
	m_Sprite.Render(x, y);
}
