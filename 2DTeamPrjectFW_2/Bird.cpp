#include "stdafx.h"
#include "Bird.h"
#include "DXApp.h"

Bird::Bird ()
{
}


Bird::~Bird ()
{
}

void Bird::Init ()
{
	vBird.clear ();
	m_WorldX = PLAYER->GetWorldX ();
	m_WorldY = PLAYER->GetWorldY () - 40;
	_BirdXY.BirdX = m_WorldX;
	_BirdXY.BirdY = m_WorldY;
	starttimer = 70;
	timer = 50;
	UpDowntimer = 50;
	Left = false;
	_Attckbird.Init ();
	_Egg.Init ();
	UpDownSpeed = 0.8f;
	Bird_useW = false;

}

void Bird::Update ()
{

	if (starttimer < 0)
	{
		if (timer < 0)
		{
			_BirdXY.BirdX = PLAYER->GetWorldX ();
			_BirdXY.BirdY = PLAYER->GetWorldY () - 40;
			vBird.push_back ( _BirdXY );
		}
		//타이머 reset
		if (timer < 0)
		{
			timer = 50;
		}
		savesize = vBird.size ();
		if (vBird.size () > 0 && getDistance ( m_WorldX, m_WorldY, vBird[0].BirdX, vBird[0].BirdY ) > 5)
		{
			float saveangle = getAngle ( m_WorldX, m_WorldY, vBird[0].BirdX, vBird[0].BirdY );

			m_WorldX += cos ( saveangle ) * 3;
			m_WorldY -= -sin ( saveangle ) * 3;
			if (cos ( saveangle ) * 3 < 0) { Left = true; _Egg.GetLEFT ( Left ); }
			if (cos ( saveangle ) * 3 >= 0) { Left = false; _Egg.GetLEFT ( Left ); }
			if (getDistance ( m_WorldX, m_WorldY, vBird[0].BirdX, vBird[0].BirdY ) < 5)
			{
				vBird.erase ( vBird.begin () );
			}
		}

		// 파랑새가 저장된 위치에 정확히 도달했다면  백터에 첫번째 값 삭제 
		if (vBird.size () > 0 && getDistance ( m_WorldX, m_WorldY, vBird[0].BirdX, vBird[0].BirdY ) < 5)
		{
			vBird.erase ( vBird.begin () );
		}
		//새  UPDOWN
		switch (UpDowntimer)
		{
		case 50:
			m_WorldY -= UpDownSpeed;
			break;
		case 45:
			m_WorldY -= UpDownSpeed;
			break;
		case 40:
			m_WorldY -= UpDownSpeed;
			break;
		case 35:
			m_WorldY -= UpDownSpeed;
			break;
		case 30:
			m_WorldY -= UpDownSpeed;
			break;
		case 25:
			m_WorldY += UpDownSpeed;
			break;
		case 20:
			m_WorldY += UpDownSpeed;
			break;
		case 15:
			m_WorldY += UpDownSpeed;
			break;
		case 10:
			m_WorldY += UpDownSpeed;
			break;
		case 5:
			m_WorldY += UpDownSpeed;
			break;
		case 0:
			m_WorldY += UpDownSpeed;
			break;
		}


		// 새 돌기돌기

		if (KEYMANAGER->isOnceKeyDown ( 'W' ))
		{
			if (_Egg.GetEggnum () > 0)
			{
				_Egg.DeleteEgg ();
				_Attckbird.SetupAttbird ();
			}
			Bird_useW = true;
		}
		if (ITEMMANAGER->GetIsMakeEgg())
		{
			_Egg.AcquireEgg();
			ITEMMANAGER->SetIsMakeEgg();
		}
		if (KEYMANAGER->isOnceKeyDown ( 'R' ))
		{
			_Egg.AcquireEgg ();
		}
		//좌표 업데이트 + 가져오기 
		_Egg.GetBirdX ( m_WorldX, m_WorldY );
		_Egg.Update ();
		_Attckbird.Update ();
		//타이머 감소
		timer--;
		// 공격새에게 좌표값 넘겨주기 
		UpDowntimer--;
		if (UpDowntimer == 0) UpDowntimer = 50;
	}

	else if (starttimer >= 0)
	{

		m_WorldX = PLAYER->GetWorldX ();
		m_WorldY = PLAYER->GetWorldY () - 40;
		starttimer--;
	}
	_Attckbird.Getbird_worldX ( m_WorldX );
	_Attckbird.Getbird_worldY ( m_WorldY );

}

void Bird::Render ()
{
	WCHAR str[128];
	CAMERA->WorldToScreen ( this );
	if (Left) SPRITEMANAGER->FindSprite ( "새" )->XFlip ();
	if (Left) SPRITEMANAGER->FindSprite ( "새_W사용" )->XFlip ();
	_Egg.Render ();
	if (!Bird_useW) SPRITEMANAGER->FindSprite ( "새" )->Render ( m_ScreenX, m_ScreenY );
	else SPRITEMANAGER->FindSprite ( "새_W사용" )->Render ( m_ScreenX, m_ScreenY );

	if (SPRITEMANAGER->FindSprite ( "새_W사용" )->GetFrameX () == 8) Bird_useW = false;
	_Attckbird.Render ();
}


