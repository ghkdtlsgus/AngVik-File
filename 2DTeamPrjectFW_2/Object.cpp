#include "stdafx.h"
#include "Object.h"


Object::Object ()
{
	m_WorldX = 0.f;
	m_WorldY = 0.f;
	m_Width  = 0;
	m_Height = 0;
	m_isDestroy = false;
	m_isFloor = false;
	m_Speed = 0;
	m_JumpSpeed = 0;
	m_GravityAccel = 0;
	m_isJump = false;
}

void Object::Move ()
{
	m_WorldX += m_MoveX;
	m_WorldY += m_MoveY;

	m_MoveX = m_MoveY = 0;
}

void Object::Jump ()
{
	if (KEYMANAGER->isStayKeyDown ( 'S' ))
	{
		// 점프 하는 순간
		m_isJump = true;
		m_isFloor = false;
		// 점프 등속운동
		m_MoveY -= 10;
	}
}

void Object::Collision ()
{
}

void Object::UpdateInGameWorld ()
{
	// 게임 세계에서 오브젝트는 바닥에 있지 않는 이상 그 어떤 상황에서든 중력을 작용 받는다.
	if (!m_isFloor)
	{
		m_GravityAccel += GRAVITY;
		m_MoveY += m_GravityAccel;

		// 중력가속도 제한
		if (m_MoveY > MAX_GRAVITY_ACCEL)
			m_MoveY = MAX_GRAVITY_ACCEL;
	}


	//// 컬라이더 갱신 (중력 값을 적용 받았기 때문에 컬라이더도 가상으로 이동)
	m_Collider.Update (m_WorldX + m_MoveX, m_WorldY + m_MoveY);


	bool isFloor = false;
	list<Collider>* terrainList = TERRAIN->GetTerrainCollider ();

	for (list<Collider>::iterator iter = terrainList->begin ();
		iter != terrainList->end ();
		++iter)
	{
		// 자기 자신은 충돌에서 제외
		// 바닥하고 충돌하면
		if ((*iter).GetColor () == Collider::COLOR_GREEN)
		{
				if (m_Collider.RectOnRect ( *iter ))
				{
					// 바닥 처리
					ProcessFloor ( *iter );

					isFloor = true;
				}
		}
		// 바닥 선형 충돌
		if (( *iter ).GetColor () == Collider::COLOR_BLUE)
		{
			if (( *iter ).LineInRect ( m_Collider ))
			{
				// 선형 보간 
				float px1 = ( *iter ).GetPointX1 ();
				float px2 = ( *iter ).GetPointX2 ();
				float py1 = ( *iter ).GetPointY1 ();
				float py2 = ( *iter ).GetPointY2 ();
				float height = ( *iter ).GetPointY2 () - ( *iter ).GetPointY1 ();
				float width = ( *iter ).GetPointX2 () - ( *iter ).GetPointX1 ();
				ProcessFloor ( *iter );
				m_WorldY = py1 + ( ( ( m_WorldX - px1 ) / ( px2 - px1 ) ) * height);
				m_WorldY -= m_Collider.GetHeight ();
				isFloor = true;
			}
		}
		// 사이드와 충돌할 때
		if ((*iter).GetColor () == Collider::COLOR_RED)
		{
			// 사이드와 충돌하면
			if (m_Collider.RectInRect ( *iter ))
			{
				m_MoveX = 0;
			}
		}

	}

	// 화면 밖에 나가면
	if (m_Collider.GetLeft () < 0)
		m_MoveX = 0;
	if (m_Collider.GetRight () > CAMERA->GetWorldWidth ())
		m_MoveX = 0;

	// 바닥에 있지 않다면 공중에 있는 것이므로 낙하함.
	if (!isFloor)
	{
		m_isFloor = false;
	}
}

void Object::ProcessFloor (Collider collider)
{
	// 바닥위에 있다는 것을 처리
	m_isFloor = true;
	// 중력 가속도 초기화
	m_GravityAccel = 0;
	// 오브젝트 위치 조정
	m_WorldY = collider.GetTop () - m_Collider.GetHeight();
	m_MoveY = 0;
}

void Object::Init ( string spriteKey )
{
	m_Sprite = SPRITEMANAGER->InsertSpriteData ( spriteKey );
}

void Object::Init ( string spriteKey, float x, float y )
{
	m_Sprite = SPRITEMANAGER->InsertSpriteData ( spriteKey );
	m_WorldX = x;
	m_WorldY = y;
}

Object::~Object ()
{
}