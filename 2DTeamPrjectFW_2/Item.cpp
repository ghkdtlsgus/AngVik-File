#include "stdafx.h"
#include "Item.h"


Item::Item()
{
	m_Height = 50;
	m_Width = 50;
	IsThrowRance = IsThrowBoomerang = false;
	ThrowSpeed = 8;
	AttackTimeCount = 0;
}


Item::~Item()
{
}

void Item::Init(E_ITEM_KIND I_KIND, E_ITEM_ELEMENT I_ELEMENT, float x, float y)
{
	m_ITEM_KIND = I_KIND;
	m_ITEM_ELEMENT = I_ELEMENT;
	m_WorldX = x;
	m_WorldY = y;
	switch (m_ITEM_KIND)
	{
	case ITEM_WEAPON:m_Sprite = SPRITEMANAGER->InsertSpriteData("¾ÆÀÌÅÛ¹«±â");
		if (m_ITEM_ELEMENT == ITEM_ICE)m_Width = 50;
		else
		m_Width = 100;
		m_Height = 35;
		break;
	case ITEM_HELMET:m_Sprite = SPRITEMANAGER->InsertSpriteData("¾ÆÀÌÅÛÇï¸ä");
		m_Width = 30;
		m_Height = 30;
		break;
	case ITEM_ARMOR:m_Sprite = SPRITEMANAGER->InsertSpriteData("¾ÆÀÌÅÛ°©¿Ê");
		m_Width = 30;
		m_Height = 30;
		break;
	case ITEM_OILE:m_Sprite = SPRITEMANAGER->InsertSpriteData("¾ÆÀÌÅÛ¹°¾à");
		m_Width = m_Height= 25;
		break;
	}
	m_Collider.Init(x, y, m_Width, m_Height);
	ItemElemetSetting();
}

void Item::Update()
{
		m_Collider.Update(m_WorldX, m_WorldY);
	
	if(!IsThrowRance&&!IsThrowBoomerang)
	UpdateInGameWorld ();

	Move ();
}

void Item::Render()
{
	CAMERA->WorldToScreen(this);
	m_Collider.Render();
	m_Sprite.Render(m_ScreenX, m_ScreenY);
}

void Item::ItemElemetSetting()
{
	switch (m_ITEM_ELEMENT)
	{
	case ITEM_IRON:m_Sprite.SetFrameX(0);
		AttackCount = 7;
		break;
	case ITEM_ICE:m_Sprite.SetFrameX(1);
		AttackCount = 3;
		break;
	case ITEM_SHEEP:m_Sprite.SetFrameX(3);
		AttackCount = 15;
		break;
	case ITEM_GOLD:m_Sprite.SetFrameX(2);
		AttackCount = 4;
		break;
	}
}

void Item::ThrowRance()
{
	if (!IsThrowRance)return;
	else
	{
		int Angle;
		if (ThrowLeft)
			Angle = 180;

		else  Angle = 0;

		m_WorldX += cosf(Angle)*ThrowSpeed;
	}

	list<Collider>* terrainList = TERRAIN->GetTerrainCollider();
	list<Collider>::iterator Iter = terrainList->begin();
	for (; Iter != terrainList->end(); Iter++)
	{
		if (Iter->GetColor() != Collider::COLOR_RED)continue;
		if (m_Collider.RectInRect(*Iter))
		{
			SOUNDMANAGER->play("¹«±âº®¿¡ºÎµúÈû");
			if (ThrowLeft)m_WorldX += 20;
			else m_WorldX -= 20;
			m_WorldY -= 5;
			IsThrowRance = false;
			break;
		}
	}
}

void Item::ThrowBoomerang()
{
	if (!IsThrowBoomerang)return;
	else
	{
		if (SOUNDMANAGER->isPauseSound("ºÎ¸Þ¶û¼Ò¸®"))SOUNDMANAGER->resume("ºÎ¸Þ¶û¼Ò¸®");
		if (!SOUNDMANAGER->isPlaySound("ºÎ¸Þ¶û¼Ò¸®"))
			SOUNDMANAGER->play("ºÎ¸Þ¶û¼Ò¸®");
		AttackTimeCount++;
		m_Sprite.SetCenterOffset(-30,0);
		m_Sprite.Rotate(AttackTimeCount * 10);

		if (AttackTimeCount < 50)
		{
			int Angle;
			if (ThrowLeft)
				Angle = 180;
			else  Angle = 0;
			m_WorldX += cosf(Angle)*ThrowSpeed;
			list<Collider>* terrainList = TERRAIN->GetTerrainCollider();
			list<Collider>::iterator Iter = terrainList->begin();
			for (; Iter != terrainList->end(); Iter++)
			{
				if (Iter->GetColor() != Collider::COLOR_RED)continue;
				if (m_Collider.RectInRect(*Iter))
				{
					SOUNDMANAGER->play("¹«±âº®¿¡ºÎµúÈû");
					AttackTimeCount += 50;
					break;
				}
			}
		}
		else
		{
			float Angle=getAngle(m_WorldX, m_WorldY, PLAYER->GetWorldX(), PLAYER->GetWorldY());
			m_WorldX += cosf(Angle)*ThrowSpeed;
			m_WorldY += -sinf(Angle)*ThrowSpeed;

			//if ÇÃ·¹ÀÌ¾î¶û Ãæµ¹ÇÏ¸é 
			if (m_Collider.RectInRect(PLAYER->GetCollider()))
			{
				SOUNDMANAGER->pause("ºÎ¸Þ¶û¼Ò¸®");
				AttackTimeCount = 0;
				IsThrowBoomerang = false;
				m_Sprite.Rotate(0);
				
				if (PLAYER->GetB_Weapon() == nullptr)PLAYER->SetB_Weapon(this);
				else if(PLAYER->GetF_Weapon() == nullptr)PLAYER->SetF_Weapon(this);
				else INVENTORY->GetInventory()->push_back(this);
				Destroy();
			}
		}
	}
}