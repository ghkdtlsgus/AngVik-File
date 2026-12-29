#include "stdafx.h"
#include "Greenbullet.h"


Greenbullet::Greenbullet ()
{
}


Greenbullet::~Greenbullet ()
{
}

void Greenbullet::init ()
{

}

void Greenbullet::release ()
{
}

void Greenbullet::Update ()
{

	GbulletMove ();
	MoveBoss ();
}

void Greenbullet::Render ()
{
	for (m_IterBoomerang = m_vBoomerang.begin (); m_IterBoomerang != m_vBoomerang.end (); m_IterBoomerang++)
	{
		float screenX, screenY;
		CAMERA->WorldToScreen ( &screenX, &screenY, m_IterBoomerang->X - 5, m_IterBoomerang->Y - 5 );
		m_IterBoomerang->collider.Render ();
		m_IterBoomerang->image.Render ( screenX, screenY );

	}
	for (m_Itergbullet = m_vgbullet.begin (); m_Itergbullet != m_vgbullet.end (); m_Itergbullet++)
	{

		float screenX, screenY;
		CAMERA->WorldToScreen ( &screenX, &screenY, m_Itergbullet->X - 5, m_Itergbullet->Y - 5 );
		m_Itergbullet->gbullet.Render ( screenX, screenY );

	}
	for (m_IterBossbullet = m_vBossbullet.begin (); m_IterBossbullet != m_vBossbullet.end (); m_IterBossbullet++)
	{
		float screenX, screenY;
		CAMERA->WorldToScreen ( &screenX, &screenY, m_IterBossbullet->degreeX, m_IterBossbullet->degreeY );
		m_IterBossbullet->collider.Render ();
		m_IterBossbullet->Collider2.Render ();
		m_IterBossbullet->gbullet.Render ( screenX, screenY );
		CAMERA->WorldToScreen ( &screenX, &screenY, m_IterBossbullet->degreeX2, m_IterBossbullet->degreeY2 );
		m_IterBossbullet->gbullet.Render ( screenX, screenY );
		//(-cosf(m_IterBossbullet->degree) *20+m_IterBossbullet->X
		//, (-sinf(m_IterBossbullet->degree)) * 20 + m_IterBossbullet->Y);
	}
}

void Greenbullet::fireGbullet ( float startX, float startY, float EndX, float EndY )
{
	tagGbullet Gbullet;

	Gbullet.X = Gbullet.fireX = startX;
	Gbullet.Y = Gbullet.fireY = startY;

	Gbullet.Angle = getAngle ( startX, startY, EndX, EndY );
	Gbullet.speed = 5.0f;
	Gbullet.gbullet = SPRITEMANAGER->InsertSpriteData ( "식물총알" );

	Gbullet.collider.Init ( Gbullet.X, Gbullet.Y, 10, 10 );
	Gbullet.Range = 1000;
	m_vgbullet.push_back ( Gbullet );
	SOUNDMANAGER->play ( "식물총알발사", 0.7 );
}

void Greenbullet::fireGbulletRange ( float startX, float startY, float EndX, float EndY, int Range )
{

	tagGbullet Gbullet;
	Gbullet.X = Gbullet.fireX = startX;
	Gbullet.Y = Gbullet.fireY = startY;
	Gbullet.Angle = getAngle ( startX, startY, EndX, EndY );
	Gbullet.speed = 5.0f;

	Gbullet.gbullet = SPRITEMANAGER->InsertSpriteData ( "나무잎" );

	Gbullet.collider.Init ( Gbullet.X, Gbullet.Y, 10, 10 );
	Gbullet.Range = Range;

	m_vgbullet.push_back ( Gbullet );

}

void Greenbullet::fireBossbulletRange ( float startX, float startY, float EndX, float EndY )
{

	tagGbullet Gbullet;

	Gbullet.X = Gbullet.fireX = Gbullet.degreeX = startX;
	Gbullet.Y = Gbullet.fireY = Gbullet.degreeY = startY;

	Gbullet.Angle = getAngle ( startX, startY, EndX, EndY );
	Gbullet.speed = 5.0f;
	Gbullet.gbullet = SPRITEMANAGER->InsertSpriteData ( "불" );
	Gbullet.Collider2.Init ( Gbullet.X, Gbullet.Y, 30, 30 );
	Gbullet.collider.Init ( Gbullet.X, Gbullet.Y, 30, 30 );
	Gbullet.Range = getDistance ( startX, startY, EndX, EndY ) * 2;
	Gbullet.degree = 0;
	Gbullet.degree2 = 210;


	m_vBossbullet.push_back ( Gbullet );
	SOUNDMANAGER->play ( "화르륵", 0.7 );


}

void Greenbullet::GbulletMove ()
{
	for (m_Itergbullet = m_vgbullet.begin (); m_Itergbullet != m_vgbullet.end ();)
	{

		m_Itergbullet->X += cosf ( m_Itergbullet->Angle ) * m_Itergbullet->speed;
		m_Itergbullet->Y += ( -sinf ( m_Itergbullet->Angle ) ) * m_Itergbullet->speed;
		//각도 *PI/180*180/PI

		m_Itergbullet->gbullet.Rotate ( -( m_Itergbullet->Angle ) * 180 / PI );
		m_Itergbullet->collider.Update ( m_Itergbullet->X, m_Itergbullet->Y );
		terrainList = TERRAIN->GetTerrainCollider ();
		for (list<Collider>::iterator iter = terrainList->begin ();
			iter != terrainList->end ();
			++iter)
		{

			if (m_Itergbullet->collider.RectInRect ( *iter ))
			{
				m_Itergbullet = m_vgbullet.erase ( m_Itergbullet );
				return;
			}

		}
		if (m_Itergbullet->collider.RectInRect ( PLAYER->GetCollider () ))
		{
			m_Itergbullet = m_vgbullet.erase ( m_Itergbullet );
			PLAYER->SetAttacked (); // 식물 총알하고 플레이어 충돌 
			return;
		}
		if (m_Itergbullet->Range < getDistance ( m_Itergbullet->fireX, m_Itergbullet->fireY,
			m_Itergbullet->X, m_Itergbullet->Y ))
		{

			m_Itergbullet = m_vgbullet.erase ( m_Itergbullet );
		}
		else
		{
			m_Itergbullet++;
		}

	}


}

void Greenbullet::MoveBoss ()
{
	for (m_IterBossbullet = m_vBossbullet.begin (); m_IterBossbullet != m_vBossbullet.end ();)
	{

		m_IterBossbullet->X += cosf ( m_IterBossbullet->Angle ) * m_IterBossbullet->speed;
		m_IterBossbullet->Y += ( -sinf ( m_IterBossbullet->Angle ) ) * m_IterBossbullet->speed;
		//각도 *PI/180*180/PI
		m_IterBossbullet->degreeX = -cosf ( m_IterBossbullet->degree ) * 50 + m_IterBossbullet->X;
		m_IterBossbullet->degreeY = -sinf ( m_IterBossbullet->degree ) * 50 + m_IterBossbullet->Y;
		m_IterBossbullet->degreeX2 = -cosf ( m_IterBossbullet->degree2 ) * 50 + m_IterBossbullet->X;
		m_IterBossbullet->degreeY2 = -sinf ( m_IterBossbullet->degree2 ) * 50 + m_IterBossbullet->Y;

		m_IterBossbullet->collider.Update ( m_IterBossbullet->degreeX, m_IterBossbullet->degreeY );

		m_IterBossbullet->Collider2.Update ( m_IterBossbullet->degreeX2, m_IterBossbullet->degreeY2 );

		m_IterBossbullet->degree += 0.3;
		m_IterBossbullet->degree2 += 0.3;

		terrainList = TERRAIN->GetTerrainCollider ();

		if (m_IterBossbullet->collider.RectInRect ( PLAYER->GetCollider () ))
		{
			m_IterBossbullet = m_vBossbullet.erase ( m_IterBossbullet );
			PLAYER->SetAttacked (); // 식물 총알하고 플레이어 충돌 
			return;
		}
		if (m_IterBossbullet->Range < getDistance ( m_IterBossbullet->fireX, m_IterBossbullet->fireY,
			m_IterBossbullet->X, m_IterBossbullet->Y ))
		{

			m_IterBossbullet = m_vBossbullet.erase ( m_IterBossbullet );
		}
		else
		{
			m_IterBossbullet++;
		}

	}
}



void Greenbullet::fireBoomerang ( float startX, float startY, float EndX, float EndY )
{
	tagBoomerang boomerang;
	boomerang.X = boomerang.fireX = startX;
	boomerang.Y = boomerang.fireY = startY;
	boomerang.Range = getDistance ( startX, startY, EndX, EndY );
	boomerang.collider.Init ( boomerang.X, boomerang.Y, 25, 25 );
	boomerang.speed = 5.0f;
	boomerang.Angle = getAngle ( startX, startY, EndX, EndY );
	boomerang.Return = false;
	boomerang.image = SPRITEMANAGER->InsertSpriteData ( "부메랑" );
	boomerang.imageAngle = 0;
	m_vBoomerang.push_back ( boomerang );
	SOUNDMANAGER->play ( "부메랑던지기", 0.7 );
}

void Greenbullet::MoveBoomerang ( float EndX, float EndY )
{

	for (m_IterBoomerang = m_vBoomerang.begin (); m_IterBoomerang != m_vBoomerang.end (); m_IterBoomerang++)
	{

		m_IterBoomerang->image.Rotate ( m_IterBoomerang->imageAngle );
		m_IterBoomerang->imageAngle += 30;
		if (m_IterBoomerang->Range < getDistance ( m_IterBoomerang->fireX, m_IterBoomerang->fireY, m_IterBoomerang->X, m_IterBoomerang->Y ))
		{
			m_IterBoomerang->fireX = m_IterBoomerang->X;
			m_IterBoomerang->fireY = m_IterBoomerang->Y;
			m_IterBoomerang->Return = true;
		}

		if (m_IterBoomerang->Return == false)
		{
			m_IterBoomerang->X += +cosf ( m_IterBoomerang->Angle )*m_IterBoomerang->speed;
			m_IterBoomerang->Y += -sinf ( m_IterBoomerang->Angle )*m_IterBoomerang->speed;
		}
		else if (m_IterBoomerang->Return == true)
		{
			m_IterBoomerang->Angle = getAngle ( m_IterBoomerang->fireX, m_IterBoomerang->fireY, EndX, EndY );
			m_IterBoomerang->X += +cosf ( m_IterBoomerang->Angle )*m_IterBoomerang->speed;
			m_IterBoomerang->Y += -sinf ( m_IterBoomerang->Angle )*m_IterBoomerang->speed;
			m_IterBoomerang->Range = getDistance ( m_IterBoomerang->fireX, m_IterBoomerang->fireY, EndX, EndY );
			if (m_IterBoomerang->Range < getDistance ( m_IterBoomerang->fireX, m_IterBoomerang->fireY, m_IterBoomerang->X, m_IterBoomerang->Y ))
			{
				m_IterBoomerang = m_vBoomerang.erase ( m_IterBoomerang );
				return;
			}

		}
		m_IterBoomerang->collider.Update ( m_IterBoomerang->X, m_IterBoomerang->Y );


	}

}