#include "stdafx.h"
#include "Sheep.h"

Sheep::Sheep()
{
}

Sheep::~Sheep()
{
}

void Sheep::Init(bool left)
{
	MoveCount = JumpCount= JumpPower=0;
	Speed = 3.f;
	IsJump = false;
	m_WorldX = PLAYER->GetWorldX();
	m_WorldY = PLAYER->GetWorldY()-40;
	m_Height = 25;
	m_Width = 50;
	m_Sprite = SPRITEMANAGER->InsertSpriteData("아이템양");
	m_Collider.Init(m_WorldX, m_WorldY, 50, 25);
	IsLeft = left;
}

void Sheep::Update()
{
	if(IsLeft)m_Sprite.Flip();
	m_Collider.Update(m_WorldX, m_WorldY);
	MoveCount++;

	if (IsJump)
	{
		JumpCount++;
		m_MoveY -= 5;
		if (JumpCount > JumpPower)
		{
			JumpCount = 0;
			IsJump = false;
			m_Sprite.SetFrameX(0);
		}
		if(JumpCount<5)m_Sprite.SetFrameX(2);
		else if(JumpCount<10)m_Sprite.SetFrameX(3);
	}
		if (MoveCount % 16 == 0)m_Sprite.SetFrameX(1);
		else if (MoveCount % 8 == 0)m_Sprite.SetFrameX(0);

	UpdateInGameWorld();
	if(IsLeft)
	m_MoveX -= Speed;
	else m_MoveX += Speed;
	Move();
	if (MoveCount > 200)IsBoom = true;
}

void Sheep::Render()
{
	CAMERA->WorldToScreen(this);
	m_Collider.Render();
	m_Sprite.Render(m_ScreenX, m_ScreenY);
}

void Sheep::Boom()
{
	m_Width = m_Height = 100;
	m_Collider.Init(m_WorldX-25, m_WorldY-35,100,100);
	//오브젝트 충돌체크  //몬스터,플레이어
	EFFECTMANAGER->CreateEffect("펑", m_WorldX, m_WorldY);
	EFFECTMANAGER->CreateEffect("파티클", m_WorldX, m_WorldY);

	//스프라이트 추가 하기
	//m_isDestroy = true;
}

void Sheep::UpdateInGameWorld()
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
	m_Collider.Update(m_WorldX + m_MoveX, m_WorldY + m_MoveY);


	bool isFloor = false;
	list<Collider>* terrainList = TERRAIN->GetTerrainCollider();

	for (list<Collider>::iterator iter = terrainList->begin();
		iter != terrainList->end();
		++iter)
	{
		// 자기 자신은 충돌에서 제외
		// 바닥하고 충돌하면
		if ((*iter).GetColor() == Collider::COLOR_GREEN)
		{
			if (m_Collider.RectOnRect(*iter))
			{
				IsJump = true;
				JumpPower = 20 + rand() % 6;
				m_MoveY -= 10;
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
				IsJump = true;
				JumpPower = 20 + rand() % 6;
				m_MoveY -= 10;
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
				Speed = rand() % 3 + 2;
				m_MoveX = 0;
				if (IsLeft)
					IsLeft = false;
				else IsLeft = true;
			}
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
}
