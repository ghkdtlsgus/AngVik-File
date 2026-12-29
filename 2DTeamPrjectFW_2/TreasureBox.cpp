#include "stdafx.h"
#include "TreasureBox.h"


TreasureBox::TreasureBox()
{
}


TreasureBox::~TreasureBox()
{
}

void TreasureBox::Init(float x,float y)
{
	m_WorldX = x;
	m_WorldY = y;
	m_Collider.Init(x, y, 50, 50);
	IsOpen =false;
	IsUpdate = true;
	OpenCount = 0;
	m_Sprite= SPRITEMANAGER->InsertSpriteData("보물상자");
}

void TreasureBox::Update()
{
	if (!IsUpdate)return;

		if (m_Collider.RectInRect(PLAYER->GetCollider()))IsOpen = true;
		if (IsOpen)
		{
			OpenCount++;
			if (OpenCount / 5 > m_Sprite.GetMaxFrameX()-2)
			{
				ITEMMANAGER->MakeItem(rand() % 4, rand() % 4, m_WorldX, m_WorldY - 20);
				IsUpdate = false;
			}
			if (OpenCount % 5 == 0)m_Sprite.SetFrameX(OpenCount / 5);
		}
		Move();
}

void TreasureBox::Render()
{
	CAMERA->WorldToScreen(this);
	m_Sprite.Render(m_ScreenX, m_ScreenY);
}
