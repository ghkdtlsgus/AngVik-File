#include "stdafx.h"
#include "Attckbird.h"


Attckbird::Attckbird ()
{
}


Attckbird::~Attckbird ()
{
}

void Attckbird::Init ()
{
	vAttbird.clear ();
	m_Sprite = SPRITEMANAGER->InsertSpriteData ( "공격새" );
	m_WorldX = PLAYER->GetWorldX ();
	m_WorldY = PLAYER->GetWorldY () - 40;
	is_Colir = false;
}

void Attckbird::Update ()
{

	m_WorldX = PLAYER->GetWorldX ();
	m_WorldY = PLAYER->GetWorldY ();

	for (viAttbird = vAttbird.begin (); viAttbird != vAttbird.end (); ++viAttbird)
	{
		if (!SOUNDMANAGER->isPlaySound ( "새소리" ))
			SOUNDMANAGER->play ( "새소리", 1.0f );
		//중심점(+) , radsec(반지름길이*)
		( *viAttbird ).xy.x = -cosf ( ( ( *viAttbird ).angle * 6 + 90 ) * PI / 180 ) * ( *viAttbird ).r + worldX_bird;
		( *viAttbird ).xy.y = -sinf ( ( ( *viAttbird ).angle * 6 + 90 ) * PI / 180 ) * ( *viAttbird ).r + worldY_bird;
		float Saveangle = getAngle ( ( *viAttbird ).xy.x, ( *viAttbird ).xy.y, worldX_bird, worldY_bird );
		/*if (((*viAttbird).savexy.x != (*viAttbird).xy.x) &&
		((*viAttbird).savexy.y != (*viAttbird).xy.y))
		{
		EFFECTMANAGER->CreateEffect("연기", (*viAttbird).xy.x + 10, (*viAttbird).xy.y + 40);
		}*/
		if (( *viAttbird ).timer == 0)
		{
			EFFECTMANAGER->CreateEffect ( "연기", ( *viAttbird ).xy.x + 10, ( *viAttbird ).xy.y + 40 );
			( *viAttbird ).timer = 2;
		}

		( *viAttbird ).r += 0.5f;
		( *viAttbird ).angle += 0.5f;
		int aa = ( (int)( Saveangle * 180 / PI ) % 360 );
		if (aa <90 && aa > -90)
		{
			( *viAttbird ).LEFT = false;

		}
		else ( *viAttbird ).LEFT = true;
		( *viAttbird ).savexy.x = ( *viAttbird ).xy.x;
		( *viAttbird ).savexy.y = ( *viAttbird ).xy.y;
		( *viAttbird ).timer--;
		( *viAttbird ).m_Collider.Update ( ( *viAttbird ).xy.x, ( *viAttbird ).xy.y );


	}

	//거리가 200 초과시 삭제
	for (viAttbird = vAttbird.begin (); viAttbird != vAttbird.end (); )
	{
		if (( *viAttbird ).r > 390)
		{

			viAttbird = vAttbird.erase ( viAttbird );
		}
		else
		{
			++viAttbird;
		}
	}



	bool isErase = false;
	for (viAttbird = vAttbird.begin (); viAttbird != vAttbird.end (); ++viAttbird)
	{
		for (list<Monster>::iterator iter = STAGE->GetMonsterList ()->begin ();
			iter != STAGE->GetMonsterList ()->end (); )
		{
			if (( *viAttbird ).m_Collider.RectInRect ( ( *iter ).GetCollider () ))
			{
				( *iter ).DownHp ();
				viAttbird = vAttbird.erase ( viAttbird );
				isErase = true;
				break;
			}
			else
			{
				++iter;
			}
		}

		if (isErase)
		{
			break;
		}
	}

}

void Attckbird::Render ()
{

	for (viAttbird = vAttbird.begin (); viAttbird != vAttbird.end (); ++viAttbird)
	{
		m_WorldX = ( *viAttbird ).xy.x;
		m_WorldY = ( *viAttbird ).xy.y;
		CAMERA->WorldToScreen ( this );
		if (( *viAttbird ).LEFT) m_Sprite.XFlip ();
		m_Sprite.Render ( m_ScreenX, m_ScreenY );
		( *viAttbird ).m_Collider.Render ();

	}
}

void Attckbird::SetupAttbird ()
{
	_Info.r = 1.0f;
	_Info.angle = 1.0f;
	_Info.xy.x = 0;
	_Info.xy.y = 0;
	_Info.savexy.x = 0;
	_Info.savexy.y = 0;
	_Info.timer = 2;
	_Info.LEFT = true;
	_Info.m_Collider.Init ( worldX_bird, worldY_bird, 50, 70 );
	vAttbird.push_back ( _Info );
}
