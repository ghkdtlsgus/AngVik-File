#include "stdafx.h"
#include "Obstacle.h"


Obstacle::Obstacle ()
{
	m_Sprite = SPRITEMANAGER->InsertSpriteData ( "나무가지" );
	m_isColl = true;
	isTree = false;
}


Obstacle::~Obstacle ()
{
}

void Obstacle::Update ()
{
	//타이머 
	if (Timer > 49)
	{
		Timer = 0;
		EraseTime = GetTickCount ();
		m_isColl = false;
	}
	if (!m_isColl&&EraseTime + 1000 < GetTickCount ())
	{
		m_isColl = true;
	}
	// 렉트 업데이트
	m_Collider.Update ( m_WorldX, m_WorldY );
	m_Collider.GetColor ();


	//UpdateInGameWorld ();
	// 충돌판정
	if (m_isColl)
	{
		if (( PLAYER->GetCollider ().RectOnRectObstacle ( m_Collider ) ))
		{
			//PLAYER->SetMoveY ( 0 );
			++Timer;
		}
		else Timer = 0;
	}

}

void Obstacle::Render ()
{
	CAMERA->WorldToScreen ( this );

	if (Is_exist)
	{
		if (!Left) SPRITEMANAGER->FindSprite ( "나무가지" )->Flip ();
		SetframeX = ( Timer /10 );
		SPRITEMANAGER->FindSprite ( "나무가지" )->SetFrameX ( SetframeX );
		if (m_isColl)
		{
			SPRITEMANAGER->FindSprite ( "나무가지" )->Render ( m_ScreenX, m_ScreenY );
			m_Collider.Render ();
		}
	}
}

