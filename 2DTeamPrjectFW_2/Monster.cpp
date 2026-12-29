#include "stdafx.h"
#include "Monster.h"


Monster::Monster ()
{

}


Monster::~Monster ()
{

}

void Monster::Init ( DXSprite sprite, string monsterName, float width, float height )
{
	terrainList = TERRAIN->GetTerrainCollider ();
	m_Greenbullet.init ();
	egg.Init ();

	m_Sprite = sprite;
	m_Name = monsterName;
	m_HP = 1;
	m_Attckbird.Init ();
	if (m_Name == "원숭이")
	{

		Gravity = 1;
		m_state = LEFTMOVE;
		if (m_Way == true)
		{
			m_state = LEFTMOVE;
		}
		else
		{
			m_state = RIGHTMOVE;
		}

		m_Fly = false;
		m_Speed = 2.f;
		m_HP = 1;
		m_Collider.Init ( 0, 0, 50, 40 );
	}
	else if (m_Name == "통키")
	{
		m_state = LEFTMOVE;

		Gravity = 1;
		m_Fly = false;
		m_Speed = 2.5f;
		m_HP = 1;
		m_Collider.Init ( 0, 0, 30, 60 );

	}
	else if (m_Name == "식물")
	{
		m_state = LEFTMOVE;
		m_Fly = false;
		m_HP = 1;
		m_Collider.Init ( 0, 0, 20, 50 );
		m_AtkCount = 0;
	}
	else if (m_Name == "나무")
	{
		Gravity = 1;
		m_state = LEFTMOVE;
		m_Fly = false;
		m_Speed = 1;
		m_HP = 2;
		m_Collider.Init ( 0, 0, 40, 40 );
		m_woodImage = SPRITEMANAGER->InsertSpriteData ( "나무2" );
		setX = setY = 0;
	}
	else if (m_Name == "거북이")
	{
		Gravity = 1;
		m_state = LEFTMOVE;
		m_Fly = false;
		m_Speed = 1;
		m_HP = 1;
		m_Collider.Init ( 0, 0, 80, 40 );

	}
	else if (m_Name == "Littleman")
	{
		Gravity = 1;
		m_AtkCount = 0;
		m_state = LEFTMOVE;
		m_Fly = false;
		m_Speed = 1;
		m_HP = 1;
		m_Collider.Init ( 0, 0, 20, 35 );
		Range.Init ( 0, 0, 200, 200 );
	}
	else if (m_Name == "리더거북이")
	{
		Gravity = 1;
		m_state = LEFTMOVE;
		m_Fly = false;
		m_Speed = 2;
		m_HP = 1;
		m_Collider.Init ( 0, 0, 80, 50 );
	}
	else if (m_Name == "물고기")
	{
		Gravity = 1;
		m_state = LEFTMOVE;
		m_Fly = true;
		m_Speed = 1;
		m_HP = 1;
		fish1.Init ( 516, 264, 20, 20 );
		fishEnd.Init ( 4344, 925, 50, 50 );
		fishJump = false;
		fish2.Init ( 4722, 884, 20, 20 );
		m_Collider.Init ( 0, 0, 50, 40 );
		Range.Init ( 0, 0, 100, 40 );

	}
	else if (m_Name == "소")
	{
		Gravity = 1;
		m_state = LEFTMOVE;
		m_Fly = false;
		m_Speed = 1;
		m_HP = 1;
		m_Collider.Init ( 0, 0, 60, 40 );
		m_Accel = 3;
		Range.Init ( 0, 0, 250, 40 );
	}
	else if (m_Name == "보스3")
	{
		m_HP = 1;
		m_Collider.Init ( 0, 0, 90, 100 );
	}
	else if (m_Name == "보스L")
	{

		m_state = LEFTMOVE;


		Gravity = 1;
		m_Fly = false;
		m_Speed = 2;
		m_HP = 1;
		m_Collider.Init ( 0, 0, 50, 60 );

	}
	else if (m_Name == "보스R")
	{

		m_state = RIGHTMOVE;


		Gravity = 1;
		m_Fly = false;
		m_Speed = 2;
		m_HP = 1;
		m_Collider.Init ( 0, 0, 50, 60 );

	}
	else if (m_Name == "보스2L")
	{
		m_state = LEFTMOVE;


		Gravity = 1;
		m_Fly = false;
		m_Speed = 2;
		m_HP = 1;
		m_Collider.Init ( 0, 0, 50, 80 );
		Range.Init ( 0, 0, 200, 200 );

	}
	else if (m_Name == "보스2R")
	{
		m_state = RIGHTMOVE;


		Gravity = 1;
		m_Fly = false;
		m_Speed = 2;
		m_HP = 1;
		m_Collider.Init ( 0, 0, 50, 80 );
		Range.Init ( 0, 0, 200, 200 );

	}
}


void Monster::Update ()
{
	m_Attckbird.Update ();
	if (IsShieldTime)Shield ();


	egg.Update ();
	m_Greenbullet.Update ();

	if (m_Name == "원숭이")
	{
		MoveMongky ();
	}
	else if (m_Name == "통키")
	{
		MoveTongky ();
	}
	else if (m_Name == "식물")
	{
		MovePlent ();
	}
	else if (m_Name == "나무")
	{

		MoveWood ();

	}
	else if (m_Name == "거북이")
	{
		MoveTurtle ();
	}
	else if (m_Name == "Littleman")
	{
		MoveLittleMan ();
	}
	else if (m_Name == "리더거북이")
	{
		MoveLderTurtle ();
	}
	else if (m_Name == "물고기")
	{
		fish2.Update ( 4722, 884 );
		MoveFish ();
	}
	else if (m_Name == "소")
	{
		MoveBull ();
	}
	else if (m_Name == "보스3")
	{
		MoveBoss3 ();
	}
	else if (m_Name == "보스L")
	{
		MoveBoss ();
	}
	else if (m_Name == "보스2L")
	{
		MoveBoss2 ();
	}
	else if (m_Name == "보스R")
	{
		MoveBoss ();
	}
	else if (m_Name == "보스2R")
	{
		MoveBoss2 ();
	}
	//if(m_Collider.RectInRect(m_Attckbird.getcollider()))
	//{
	//	m_HP--;
	//}
	//PLAYER->Shield();
	if (!IsShieldTime)  //무적이아닐때 충돌체크
		Playercollision ();
	UpdateInGameWorld ();
	Move ();
	static int mongkylife = 0;
	//if (mongkylife <= 20)
	//{
	//	static int count = 0;
	//	count++;

	//	if (count % 20 == 0)
	//	{
	//		Monster monster = MONSTERMANAGER->GetMonster ( "원숭이" );

	//		monster.SetWorldX ( 516 + RND->getFromIntTo ( -50, 50 ) );
	//		monster.SetWorldY ( 164 );
	//		monster.m_Way = true;
	//		STAGE->GetMonsterList ()->push_back ( monster );
	//		mongkylife++;
	//	}
	//}

}

void Monster::Render ()
{
	m_Attckbird.Render ();

	egg.Render ();
	m_Greenbullet.Render ();
	if (!IsShieldOn)
	{
		fish1.Render ();
		CAMERA->WorldToScreen ( this );
		m_Sprite.Render ( m_ScreenX, m_ScreenY );
		if (m_Name == "나무")
		{

			CAMERA->WorldToScreen ( &screenX, &screenY, m_WorldX + setX, m_WorldY + setY );
			m_woodImage.Render ( screenX, screenY );
		}
		fish2.Render ();
		fishEnd.Render ();
		m_Collider.Render ();
		Range.Render ();
	}
}

void Monster::MoveMongky ()
{
	if (m_HP == 0)
	{
		m_state = DIE;
	}

	for (list<Collider>::iterator iter = terrainList->begin ();
		iter != terrainList->end ();
		++iter)
	{
		if (( *iter ).GetColor () == Collider::COLOR_RED)
		{
			if (m_Collider.RectInRect ( *iter ))
			{
				if (m_state == LEFTMOVE)
				{
					m_state = RIGHTMOVE;

				}
				else if (m_state == RIGHTMOVE)
				{
					m_state = LEFTMOVE;
				}
			}
		}
	}

	switch (m_state)
	{
	case LEFTMOVE:
		m_Sprite.Flip ();

		m_MoveX -= m_Speed;
		break;
	case RIGHTMOVE:

		m_MoveX += m_Speed;
		break;
	case DIE:
		DieEeffte ();
		SOUNDMANAGER->play ( "원숭이생성" );
		Destroy ();
		return;

	default:
		break;
	}
}

void Monster::MoveTongky ()
{

	for (list<Collider>::iterator iter = terrainList->begin ();
		iter != terrainList->end ();
		++iter)
	{
		if (( *iter ).GetColor () == Collider::COLOR_RED)
		{
			if (m_Collider.RectInRect ( *iter ))
			{
				if (m_state == LEFTMOVE)
				{
					m_state = RIGHTMOVE;

				}
				else if (m_state == RIGHTMOVE)
				{
					m_state = LEFTMOVE;
				}
			}
		}
	}

	if (m_HP == 0)
	{
		DieEeffte ();
		Monster monster = MONSTERMANAGER->GetMonster ( "원숭이" );
		monster.SetIsShieldTime ();
		monster.SetWorldX ( m_WorldX );
		monster.SetWorldY ( m_WorldY );
		STAGE->GetMonsterList ()->push_back ( monster );

		Destroy ();
	}

	switch (m_state)
	{
	case LEFTMOVE:
		m_Sprite.Flip ();
		m_MoveX -= m_Speed;
		break;
	case RIGHTMOVE:

		m_MoveX += m_Speed;
		break;
	case DIE:
		DieEeffte ();
		MONSTERMANAGER->CrateMonster ( m_WorldX, m_WorldY, "원숭이" );
		Destroy ();
		return;

	default:
		break;
	}
}

void Monster::MovePlent ()
{
	if (m_HP <= 0)
	{
		m_state = DIE;
		DieEeffte ();
		Destroy ();
	}
	m_AtkCount++;
	if (PLAYER->GetWorldX () < m_WorldX)
	{
		m_state = LEFTMOVE;
	}
	else if (PLAYER->GetWorldX () > m_WorldX)
	{
		m_state = RIGHTMOVE;
	}


	if (m_Sprite.GetFrameX () == 2 && m_Sprite.GetFrameY () == 2)
	{

		m_Greenbullet.fireGbullet ( m_WorldX, m_WorldY + 20, PLAYER->GetWorldX () + 25 / 2, PLAYER->GetWorldY () + 25 );
		m_Sprite.SetFrameX ( 0 );
		m_Sprite.SetFrameY ( 3 );
	}

	switch (m_state)
	{
	case LEFTMOVE:
		m_Sprite.Flip ();

		break;
	case RIGHTMOVE:

		break;
	case DIE:
		DieEeffte ();
		Destroy ();
		return;

	default:
		break;
	}
	//좌우 충돌처리 
}

void Monster::MoveWood ()
{

	setY = -35;
	if (m_HP == 0)
	{
		m_state = DIE;
	}
	if (m_HP == 1)
	{
		m_woodImage = SPRITEMANAGER->InsertSpriteData ( "나무3" );
	}

	m_AtkCount++;

	if (m_AtkCount >= 150)
	{
		m_AtkCount = 0;
		if (m_state == LEFTMOVE)
		{
			m_state = LEFTATK;
		}
		else if (m_state == RIGHTMOVE)
		{
			m_state = RIGHTATK;
		}

	}

	for (list<Collider>::iterator iter = terrainList->begin ();
		iter != terrainList->end ();
		++iter)
	{
		if (( *iter ).GetColor () == Collider::COLOR_RED)
		{
			if (m_Collider.RectInRect ( *iter ))
			{
				if (m_state == LEFTMOVE)
				{
					m_state = RIGHTMOVE;

				}
				else if (m_state == RIGHTMOVE)
				{
					m_state = LEFTMOVE;
				}
			}
		}
		if (( *iter ).GetColor () == Collider::COLOR_GREEN)
		{
			if (m_Collider.RectInRect ( *iter ))
			{
				if (( *iter ).GetLeft () > m_Collider.GetLeft ())
				{
					m_state = RIGHTMOVE;
				}
				else if (( *iter ).GetRight () < m_Collider.GetRight ())
				{
					m_state = LEFTMOVE;
				}
			}
		}

	}
	switch (m_state)
	{
	case LEFTMOVE:
		m_Sprite.Flip ();
		m_woodImage.Flip ();
		m_MoveX -= m_Speed;
		setX = -14;
		break;
	case RIGHTMOVE:
		setX = 2;
		m_MoveX += m_Speed;
		break;
	case LEFTATK:
		setX = -14;
		m_Sprite.Flip ();
		m_woodImage.Flip ();
		woodLEFT++;
		m_Greenbullet.fireGbulletRange ( m_WorldX + 10, m_WorldY + 14, m_WorldX - 200, m_WorldY + 20 + RND->getFromIntTo ( -30, 30 ), 150 );
		SOUNDMANAGER->play ( "나무", 0.7 );
		if (woodLEFT >= 20)
		{
			woodLEFT = 0;
			m_state = LEFTMOVE;

		}
		break;
	case RIGHTATK:
		setX = 2;
		woodRIGHT++;
		SOUNDMANAGER->play ( "나무", 0.7 );
		m_Greenbullet.fireGbulletRange ( m_WorldX + 30, m_WorldY + 15, m_WorldX + 200, m_WorldY + 20 + RND->getFromIntTo ( -30, 30 ), 150 );
		if (woodRIGHT >= 20)
		{
			woodRIGHT = 0;
			m_state = RIGHTMOVE;

		}
		break;
	case DIE:
		DieEeffte ();
		Destroy ();
		return;

	default:
		break;
	}

}

void Monster::MoveTurtle ()
{
	if (m_HP == 0)
	{
		m_state = DIE;
	}

	for (list<Collider>::iterator iter = terrainList->begin ();
		iter != terrainList->end ();
		++iter)
	{
		if (( *iter ).GetColor () == Collider::COLOR_RED)
		{
			if (m_Collider.RectInRect ( *iter ))
			{
				if (m_state == LEFTMOVE)
				{
					m_state = RIGHTMOVE;

				}
				else if (m_state == RIGHTMOVE)
				{
					m_state = LEFTMOVE;
				}
			}
		}
	}

	switch (m_state)
	{
	case LEFTMOVE:
		m_Sprite.Flip ();
		m_Collider.Update ( m_WorldX + 40, m_WorldY );
		m_MoveX -= m_Speed;
		break;
	case RIGHTMOVE:

		m_MoveX += m_Speed;
		break;
	case DIE:
		DieEeffte ();
		Destroy ();
		return;

	default:
		break;
	}
}

void Monster::MoveLittleMan ()
{
	if (m_HP == 0)
	{
		m_state = DIE;
	}

	for (list<Collider>::iterator iter = terrainList->begin ();
		iter != terrainList->end ();
		++iter)
	{
		if (( *iter ).GetColor () == Collider::COLOR_RED)
		{

			if (m_Collider.RectInRect ( *iter ))
			{
				if (m_state == LEFTMOVE)
				{
					m_state = RIGHTMOVE;

				}
				else if (m_state == RIGHTMOVE)
				{
					m_state = LEFTMOVE;
				}
			}
		}
		if (( *iter ).GetColor () == Collider::COLOR_GREEN)
		{
			if (m_Collider.RectInRect ( *iter ))
			{
				if (( *iter ).GetLeft () > m_Collider.GetLeft ())
				{
					m_Fly = true;
				}
				else if (( *iter ).GetRight () < m_Collider.GetRight () - 10)
				{
					m_Fly = true;
				}
			}
		}
	}

	if (m_Fly == true)
	{
		static int count = 0;
		count++;

		m_WorldY -= 5;

		switch (m_state)
		{
		case LEFTMOVE:
			m_Sprite.Flip ();
			m_MoveX -= m_Speed + 1;
			break;
		case RIGHTMOVE:

			m_MoveX += m_Speed + 1;
			break;
		}

		if (count >= 30)
		{
			count = 0;

			m_Fly = false;
		}

	}

	if (Range.RectInRect ( PLAYER->GetCollider () ))
	{
		m_AtkCount++;
	}
	if (m_AtkCount >= 100)
	{


		m_state = ATK;
	}

	switch (m_state)
	{
	case LEFTMOVE:
		m_Sprite.Flip ();
		m_MoveX -= m_Speed;
		break;
	case RIGHTMOVE:

		m_MoveX += m_Speed;
		break;
	case DIE:
		DieEeffte ();
		Destroy ();
		return;
	case ATK:

		count++;
		if (count >= 100)
		{
			count = 0;
			if (PLAYER->GetWorldX () + 25 < m_WorldX)
			{
				m_Sprite.Flip ();
			}

			m_Greenbullet.fireBoomerang ( m_WorldX, m_WorldY + 20, PLAYER->GetWorldX () + 25 / 2, PLAYER->GetWorldY () + 25 );
			if (PLAYER->GetWorldX () + 25 < m_WorldX)
			{
				m_state = LEFTMOVE;
			}
			else if (PLAYER->GetWorldX () + 25 >= m_WorldX)
			{
				m_state = RIGHTMOVE;
			}


			m_AtkCount = 0;
		}
		break;

	default:
		break;
	}
	m_Greenbullet.MoveBoomerang ( m_WorldX, m_WorldY );
	Range.Update ( m_WorldX - 100, m_WorldY - 100 );
}

void Monster::MoveLderTurtle ()
{

	if (m_HP == 0)
	{
		m_state = DIE;
	}
	for (list<Collider>::iterator iter = terrainList->begin ();
		iter != terrainList->end ();
		++iter)
	{
		if (( *iter ).GetColor () == Collider::COLOR_RED)
		{
			if (m_Collider.RectInRect ( *iter ))
			{
				if (m_state == LEFTMOVE)
				{

					m_state = RIGHTMOVE;

				}
				else if (m_state == RIGHTMOVE)
				{

					m_state = LEFTMOVE;
				}
			}
		}

	}
	switch (m_state)
	{
	case LEFTMOVE:
		m_Sprite.Flip ();
		m_MoveX -= m_Speed;
		break;
	case RIGHTMOVE:
		m_MoveX += m_Speed;
		break;
	case DIE:
	{
		DieEeffte ();
		Monster monster = MONSTERMANAGER->GetMonster ( "Littleman" );
		monster.SetIsShieldTime ();
		monster.SetWorldX ( m_WorldX );
		monster.SetWorldY ( m_WorldY );
		STAGE->GetMonsterList ()->push_back ( monster );

		monster = MONSTERMANAGER->GetMonster ( "거북이" );
		monster.SetIsShieldTime ();
		monster.SetWorldX ( m_WorldX );
		monster.SetWorldY ( m_WorldY );
		STAGE->GetMonsterList ()->push_back ( monster );

		Destroy ();
		return;
	}


	default:
		break;
	}

}

void Monster::MoveFish ()
{
	//fishEnd.Update(4344, 925);
	if (m_HP == 0)
	{
		m_state = DIE;
	}

	if (m_Collider.RectInRect ( fish1 ))
	{
		fishJump = true;
	}
	if (m_Collider.RectInRect ( fish2 ))
	{
		fishJump = true;
	}
	if (fishJump == true)
	{

		m_WorldY -= 6;
		m_Sprite.Rotate ( Gravity );
		if (count < 30)
		{
			Gravity += 3;
		}
		else
		{
			Gravity -= 3;
		}

		count++;
		if (count >= 60)
		{
			m_Sprite.Rotate ( 0 );
			Gravity = 0;
			count = 0;
			fishJump = false;
		}
	}



	if (m_Collider.RectInRect ( fishEnd ))
	{
		m_state = DIE;
	}
	Lifecount++;

	if (Lifecount >= 200)
	{
		Lifecount = 0;

		if (m_Way == false)
		{
			m_Way = true;
			Monster monster = MONSTERMANAGER->GetMonster ( "물고기" );
			monster.SetIsShieldTime ();
			monster.SetWorldX ( 5216 );
			monster.SetWorldY ( 922 );
			STAGE->GetMonsterList ()->push_back ( monster );
		}
	}

	switch (m_state)
	{
	case LEFTMOVE:

		m_WorldX -= 3;
		break;

	case DIE:
		DieEeffte ();
		Destroy ();
		return;

	default:
		break;
	}

	fish1.Update ( 4978, 870 );


}

void Monster::MoveBull ()
{
	m_state = STOP;
	if (m_HP <= 0)
	{
		m_state = DIE;
	}


	if (m_Fly == false)
	{
		Gravity = 0;
	}

	for (list<Collider>::iterator iter = terrainList->begin ();
		iter != terrainList->end ();
		++iter)
	{
		if (( *iter ).GetColor () == Collider::COLOR_RED)
		{
			if (m_Collider.RectInRect ( *iter ))
			{
				if (m_state == LEFTMOVE)
				{
					m_state = RIGHTMOVE;

				}
				else if (m_state == RIGHTMOVE)
				{
					m_state = LEFTMOVE;
				}
			}
		}
	}

	if (Range.RectInRect ( PLAYER->GetCollider () ))
	{
		if (PLAYER->GetWorldX () < m_WorldX)
		{

			m_state = LEFTATK;

		}
		else if (PLAYER->GetWorldX () > m_WorldX)
		{

			m_state = RIGHTATK;
		}
	}



	switch (m_state)
	{
	case LEFTMOVE:
		m_Sprite.Flip ();
		m_WorldX -= m_Speed;
		break;
	case RIGHTMOVE:

		m_WorldX += m_Speed;
		break;
	case STOP:
		if (PLAYER->GetWorldX () < m_WorldX)
		{
			m_Sprite.Flip ();
		}

		break;
	case LEFTATK:
		m_Sprite.Flip ();
		m_WorldX -= m_Accel;
		if (m_Accel > 0.5)
		{
			m_Accel -= 0.5;
		}
		else if (m_Accel <= 0.5)
		{

			m_Accel = 5;
			break;
		}

		break;
	case RIGHTATK:
		m_WorldX += m_Accel;
		if (m_Accel > 0.5)
		{
			m_Accel -= 0.5;
		}
		else if (m_Accel <= 0.5)
		{

			m_Accel = 5;
			break;
		}
		break;
	case DIE:
		DieEeffte ();
		Destroy ();
		return;

	default:
		break;
	}
	Range.Update ( m_WorldX - 100, m_WorldY );
	if (m_Fly == true)
	{
		Gravity += 1;
		m_WorldY += Gravity;
	}
}

void Monster::MoveBoss3 ()
{

	if (m_HP == 0)
	{
		m_state = DIE;
	}

	if (m_state == DIE)
	{

		DieEeffte ();
		

		Monster monster = MONSTERMANAGER->GetMonster ( "보스2L" );
		monster.SetIsShieldTime ();
		monster.SetWorldX ( m_WorldX );
		monster.SetWorldY ( m_WorldY );
		STAGE->GetMonsterList ()->push_back ( monster );

		monster = MONSTERMANAGER->GetMonster ( "보스2R" );
		monster.SetIsShieldTime ();
		monster.SetWorldX ( m_WorldX );
		monster.SetWorldY ( m_WorldY );
		STAGE->GetMonsterList ()->push_back ( monster );

		Destroy ();
		return;
	}
}

void Monster::MoveBoss ()
{
	if (m_HP == 0)
	{
		m_state = DIE;
	}

	for (list<Collider>::iterator iter = terrainList->begin ();
		iter != terrainList->end ();
		++iter)
	{
		if (( *iter ).GetColor () == Collider::COLOR_RED)
		{
			if (m_Collider.RectInRect ( *iter ))
			{
				if (m_state == LEFTMOVE)
				{
					m_state = RIGHTMOVE;

				}
				else if (m_state == RIGHTMOVE)
				{
					m_state = LEFTMOVE;
				}
			}
		}
	}
	switch (m_state)
	{
	case LEFTMOVE:
		m_Sprite.Flip ();

		m_MoveX -= m_Speed;
		break;
	case RIGHTMOVE:

		m_MoveX += m_Speed;
		break;
	case DIE:
	{
		DieEeffte();
		static  int bosscount = 0;
		bosscount++;
		if (bosscount >= 4)
		{
			SOUNDMANAGER->stop("Stage BGM");
			SOUNDMANAGER->play("엔딩", 0.9);
		}
		Destroy();
	}
		return;

	default:
		break;
	}
}

void Monster::MoveBoss2 ()
{


	if (m_HP == 0)
	{
		m_state = DIE;
	}

	for (list<Collider>::iterator iter = terrainList->begin ();
		iter != terrainList->end ();
		++iter)
	{
		if (( *iter ).GetColor () == Collider::COLOR_RED)
		{
			if (m_Collider.RectInRect ( *iter ))
			{
				if (m_state == LEFTMOVE)
				{
					m_state = RIGHTMOVE;

				}
				else if (m_state == RIGHTMOVE)
				{
					m_state = LEFTMOVE;
				}
			}
		}
	}
	if (Range.RectInRect ( PLAYER->GetCollider () ))
	{
		m_AtkCount++;
	}
	if (m_AtkCount >= 100)
	{
		m_state = ATK;
	}

	switch (m_state)
	{
	case LEFTMOVE:
		m_Sprite.Flip ();
		m_MoveX -= m_Speed;
		break;
	case RIGHTMOVE:

		m_MoveX += m_Speed;
		break;
	case ATK:


		count++;
		m_AtkCount++;
		if (m_AtkCount >= 80)
		{
			m_AtkCount = 0;
			m_Sprite = SPRITEMANAGER->InsertSpriteData ( "보스2" );
		}
		if (count >= 40)
		{


			if (m_Sprite.GetFrameX () == 3)
			{
				if (PLAYER->GetWorldX () + 25 < m_WorldX)
				{
					m_Sprite.Flip ();
				}
				m_Greenbullet.fireBossbulletRange ( m_WorldX, m_WorldY + 20, PLAYER->GetWorldX () + 25 / 2, PLAYER->GetWorldY () + 25 );
				if (PLAYER->GetWorldX () + 25 < m_WorldX)
				{
					m_state = LEFTMOVE;
				}
				else if (PLAYER->GetWorldX () + 25 >= m_WorldX)
				{
					m_state = RIGHTMOVE;
				}
				m_Sprite = SPRITEMANAGER->InsertSpriteData ( "보스2" );
				count = 0;
			}


			m_AtkCount = 0;
		}
		break;
	case DIE:
	{
		DieEeffte ();
		Monster monster = MONSTERMANAGER->GetMonster ( "보스L" );
		monster.SetIsShieldTime ();
		monster.SetWorldX ( m_WorldX );
		monster.SetWorldY ( m_WorldY );
		STAGE->GetMonsterList ()->push_back ( monster );

		monster = MONSTERMANAGER->GetMonster ( "보스R" );
		monster.SetIsShieldTime ();
		monster.SetWorldX ( m_WorldX );
		monster.SetWorldY ( m_WorldY );
		STAGE->GetMonsterList ()->push_back ( monster );
		Destroy ();
		return;
	}
	default:
		break;
	}
	Range.Update ( m_WorldX - 70, m_WorldY - 100 );
}

void Monster::UpdateInGameWorld ()
{
	if (!m_isFloor)
	{
		m_GravityAccel += GRAVITY;
		m_MoveY += m_GravityAccel;

		// 중력가속도 제한
		if (m_MoveY > MAX_GRAVITY_ACCEL)
			m_MoveY = MAX_GRAVITY_ACCEL;
	}


	//// 컬라이더 갱신 (중력 값을 적용 받았기 때문에 컬라이더도 가상으로 이동)
	m_Collider.Update ( m_WorldX + m_MoveX, m_WorldY + m_MoveY );





	bool isFloor = false;
	list<Collider>* terrainList = TERRAIN->GetTerrainCollider ();

for (list<Collider>::iterator iter = terrainList->begin();
	iter != terrainList->end();
	++iter)
{
	// 클리핑
	if (abs(getDistance((*iter).GetCenterX(), (*iter).GetCenterY(), m_WorldX, m_WorldY))
		> WIN_WIDTH)
	{
		continue;
	}

	// 자기 자신은 충돌에서 제외
	// 바닥하고 충돌하면
	if ((*iter).GetColor() == Collider::COLOR_GREEN)
	{
		if (m_Collider.RectOnRect(*iter))
		{

			// 바닥 처리
			ProcessFloor(*iter);

			isFloor = true;
		}
	}



	// 바닥 선형 충돌
	if ((*iter).GetColor() == Collider::COLOR_BLUE)
	{
		if ((*iter).LineInRect(m_Collider))
		{
			// 선형 보간 
			float px1 = (*iter).GetPointX1();
			float px2 = (*iter).GetPointX2();
			float py1 = (*iter).GetPointY1();
			float py2 = (*iter).GetPointY2();
			float height = (*iter).GetPointY2() - (*iter).GetPointY1();
			float width = (*iter).GetPointX2() - (*iter).GetPointX1();
			ProcessFloor(*iter);
			m_WorldY = py1 + (((m_WorldX - px1) / (px2 - px1)) * height);
			m_WorldY -= m_Collider.GetHeight();
			isFloor = true;
		}
	}
	// 사이드와 충돌할 때
	if ((*iter).GetColor() == Collider::COLOR_RED)
	{
		// 사이드와 충돌하면
		if (m_Collider.RectInRect(*iter))
		{
			//	m_MoveX = 0;
		}

		if (PLAYER->GetCollider().GetLeft() < (*iter).GetRight() && PLAYER->GetCollider().GetRight() > (*iter).GetLeft()
			&& PLAYER->GetCollider().GetTop() < (*iter).GetBottom() && PLAYER->GetCollider().GetBottom() > (*iter).GetTop())
		{
			if (PLAYER->GetCollider().GetBottom() > (*iter).GetBottom() && PLAYER->GetCollider().GetTop() <= (*iter).GetBottom())
			{
				m_MoveY = 0;
				m_isJump = false;
			}
		}
	}
}

for (list<Obstacle>::iterator iter = STAGE->m_ObstacleList.begin();
	iter != STAGE->m_ObstacleList.end();
	++iter)
{
	// 나뭇가지와
	if (m_Collider.RectOnRect((*iter).GetCollider()) && (*iter).isTree)
	{
		// 바닥 처리
		ProcessFloor((*iter).GetCollider());
		//SOUNDMANAGER->play("플레이어착지");
		isFloor = true;
	}

	if (m_Collider.RectInRect((*iter).GetCollider()) && !(*iter).IsExist() && !(*iter).isTree)
	{
		// 바닥 처리
		m_HP -= 1;
	}
}

// 화면 밖에 나가면
if (m_Collider.GetLeft() < 0)
	m_MoveX = 0;
if (m_Collider.GetRight() > CAMERA->GetWorldWidth())
m_MoveX = 0;


// 바닥에 있지 않다면 공중에 있는 것이므로 낙하함.
if (!isFloor)
{
	m_isFloor = false;
}
if (PLAYER->GetSkeleton1()->GetCollider().RectInRect(m_Collider))
PLAYER->GetSkeleton1()->SetCount(0, rand() % 10 + 10, rand() % 181);
if (PLAYER->GetSkeleton2()->GetCollider().RectInRect(m_Collider))
PLAYER->GetSkeleton2()->SetCount(0, rand() % 10 + 10, rand() % 181);
if (PLAYER->GetSkeleton3()->GetCollider().RectInRect(m_Collider))
PLAYER->GetSkeleton3()->SetCount(0, rand() % 10 + 10, rand() % 181);
if (PLAYER->GetSkeleton4()->GetCollider().RectInRect(m_Collider))
PLAYER->GetSkeleton4()->SetCount(0, rand() % 10 + 10, rand() % 181);
if (PLAYER->GetSkeleton5()->GetCollider().RectInRect(m_Collider))
PLAYER->GetSkeleton5()->SetCount(0, rand() % 10 + 10, rand() % 181);
if (PLAYER->GetSkeleton6()->GetCollider().RectInRect(m_Collider))
PLAYER->GetSkeleton6()->SetCount(0, rand() % 10 + 10, rand() % 181);

}

void Monster::DieEeffte ()
{
	for (int i = 0; i < 20; i++)
	{
		EFFECTMANAGER->CreateEffect ( "파티클", m_WorldX + 10 + RND->getFromIntTo ( -30, 30 ), m_WorldY + 10 + RND->getFromIntTo ( -30, 30 ) );
	}
	SOUNDMANAGER->play ( "몬스터죽음", 0.9 );
	EFFECTMANAGER->CreateEffect ( "펑", m_WorldX, m_WorldY );
	m_Randem = rand () % 4;
	if (m_Randem == 0)
	{
		m_Randem = rand () % 4;
		ITEMMANAGER->MakeItem ( rand () % 4, rand () % 4, m_WorldX, m_WorldY );
	}
	else if (m_Randem > 0)
	{
		m_Randem = rand () % 3;
		ITEMMANAGER->MakeEgg(m_WorldX, m_WorldY - 20);
	}

}

void Monster::Playercollision ()
{
	// 무기하고 에너미충돌 
	if (PLAYER->GetIsFrontAttack ())
	{
		if (PLAYER->GetF_Weapon () && m_Collider.RectInRect ( PLAYER->GetF_Weapon ()->GetCollider () ))
		{
			m_HP--;
			IsShieldTime = true;
			PLAYER->GetF_Weapon ()->SetAttackCount ();   //무기 내구도 -1
		}
	}
	if (PLAYER->GetIsBackAttack ())
	{
		if (PLAYER->GetB_Weapon () && m_Collider.RectInRect ( PLAYER->GetB_Weapon ()->GetCollider () ))
		{
			m_HP--;
			IsShieldTime = true;
			PLAYER->GetB_Weapon ()->SetAttackCount ();   //무기 내구도 -1
		}
	}

	//밟기 
	if (!PLAYER->GetIsShieldTime ())
	{
		if (m_Collider.RectInRect ( PLAYER->GetCollider () ))
		{
			if (PLAYER->GetCollider ().GetBottom () > m_Collider.GetTop ())
			{
				if (PLAYER->GetCollider ().GetBottom () - 10 < m_Collider.GetTop ())
				{
					PLAYER->SetIsMonsterJump ();
					m_HP--;
					IsShieldTime = true;
				}
				else
				{
					PLAYER->SetAttacked ();  //아닐떄 플레이어 체 -1
				}
			}
		}
	}
	vector<Item*> Itemlist = *ITEMMANAGER->GetItemList ();
	vector<Item*>::iterator Iter = Itemlist.begin ();
	for (; Iter != Itemlist.end (); Iter++)
	{
		if (( *Iter )->GetIsThrowRance ())  //창충돌
		{
			if (( *Iter )->GetCollider ().RectInRect ( m_Collider ))
			{
				m_HP--;
				IsShieldTime = true;
				( *Iter )->SetAttackCount ();
				( *Iter )->SetThrowLance ( false );
			}
		}
		if (( *Iter )->GetIsThrowBoomerang ())  //부메랑충돌
		{
			if (( *Iter )->GetCollider ().RectInRect ( m_Collider ))
			{
				m_HP--;
				IsShieldTime = true;
				( *Iter )->SetAttackCount ();
				( *Iter )->SetAttackTimeCount ();
			}
		}
	}
	vector<Sheep*> SheepList = *ITEMMANAGER->GetSheepList ();
	vector<Sheep*>::iterator SheepIter = SheepList.begin ();
	for (; SheepIter != SheepList.end (); SheepIter++)
	{
		if (( *SheepIter )->GetCollider ().RectInRect ( m_Collider ))
		{
			( *SheepIter )->SetIsBoom ();
			if (( *SheepIter )->GetIsBoom ())
			{
				m_HP--;
				IsShieldTime = true;
			}
		}
	}
}

void Monster::Shield ()
{
	ShieldTimeCount++;
	if (ShieldTimeCount % 8 == 0) IsShieldOn = true;
	else if (ShieldTimeCount % 4 == 0)IsShieldOn = false;

	if (ShieldTimeCount > 60)
	{
		IsShieldTime = false;
		IsShieldOn = false;
		ShieldTimeCount = 0;
	}
}








