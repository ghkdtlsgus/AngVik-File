#include "stdafx.h"
#include "Terrain.h"


Terrain::Terrain()
{
}


Terrain::~Terrain()
{
}

void Terrain::Init(DXSprite background, DXSprite totallyTerrain, list<Collider> colliderList)
{
	m_vBackground.push_back(Background());
	m_vBackground[0].image = *SPRITEMANAGER->FindSprite("배경2");

	m_vBackground.push_back(Background());
	m_vBackground[1].image = *SPRITEMANAGER->FindSprite("배경2");



	m_vBackground.push_back(Background());
	m_vBackground[2].image = *SPRITEMANAGER->FindSprite("배경1");


	m_TotallyTerrain = totallyTerrain;

	m_Width = totallyTerrain.GetWidth();
	m_Height = totallyTerrain.GetHeight();

	m_ColliderList = colliderList;

	InitWater();
	m_SecretMap = *SPRITEMANAGER->FindSprite("비밀지형");
	m_SecretCollider.Init(5300, 700, 600, 300);
	SecretCount =1;
}

void Terrain::Update()
{
	if (m_SecretCollider.RectInRect(PLAYER->GetCollider()))
	{
		if(SecretCount>=0)
		SecretCount -= 0.01;
		m_SecretMap.Alpha(SecretCount);
	}
	else
	{
		if (SecretCount<=1)
		SecretCount += 0.01;
		m_SecretMap.Alpha(SecretCount);
	}
	for (list<Collider>::iterator iter = m_ColliderList.begin();
		iter != m_ColliderList.end(); ++iter)
	{
		(*iter).Update();
	}


	m_vBackground[0].x = -CAMERA->GetWorldX() / 4;
	m_vBackground[0].y = -CAMERA->GetWorldY() / 8;

	m_vBackground[1].x = m_vBackground[0].x + m_vBackground[0].image.GetWidth();
	m_vBackground[1].y = m_vBackground[0].y;



	m_vBackground[2].x = -CAMERA->GetWorldX() / 3;
	m_vBackground[2].y = -CAMERA->GetWorldY() / 6 + 100;

	UpdateWater();
}

void Terrain::Render()
{
	for (list<Collider>::iterator iter = m_ColliderList.begin();
		iter != m_ColliderList.end(); ++iter)
	{
		(*iter).Render();
	}

	m_SecretMap.Render(m_SecretCollider.GetLeft()- CAMERA->GetWorldX(), m_SecretCollider.GetTop()- CAMERA->GetWorldY());
}

void Terrain::BGRender()
{
	for (int i = 0; i < m_vBackground.size(); ++i)
	{
		m_vBackground[i].image.Render(m_vBackground[i].x, m_vBackground[i].y);
	}

	SPRITEMANAGER->FindSprite("부분배경1")->Render(-CAMERA->GetWorldX(), -CAMERA->GetWorldY());


}

void Terrain::TerrainRender()
{
	m_TotallyTerrain.Render(-CAMERA->GetWorldX(), -CAMERA->GetWorldY());
}

void Terrain::InitWater()
{
	// 물 생성
	m_Water[0].waterCount = 12;
	m_Water[0].onceWidth = SPRITEMANAGER->FindSprite("물")->GetWidth();
	m_Water[0].onceHeight = SPRITEMANAGER->FindSprite("물")->GetHeight();
	m_Water[0].x = 4310;
	m_Water[0].y = 940;
	m_Water[0].alpha = 1.f;
	m_Water[0].speed = 2.f;
	m_Water[0].angle = 11.f;

	m_Water[1].waterCount = 11;
	m_Water[1].onceWidth = SPRITEMANAGER->FindSprite("물")->GetWidth();
	m_Water[1].onceHeight = SPRITEMANAGER->FindSprite("물")->GetHeight();
	m_Water[1].x = 4879;
	m_Water[1].y = 837;
	m_Water[1].alpha = 1.f;
	m_Water[1].speed = 2.f;
	m_Water[1].angle = -19.5f;

	for (int i = 0; i < 2; ++i)
	{
		for (int j = 0; j < m_Water[i].waterCount; ++j)
		{
			Effect water;
			water.Init("물", Effect::KIND_ONCE);
			water.SetWorldX(m_Water[i].x + cosf(m_Water[i].angle * 3.14152f / 180.f) * (j * m_Water[i].onceWidth));
			water.SetWorldY(m_Water[i].y + -sinf(m_Water[i].angle * 3.14152f / 180.f) * (j * m_Water[i].onceHeight));
			m_Water[i].waterList.push_back(water);
		}
	}
}

void Terrain::RenderWater()
{
	// 물 그리기
	for (int i = 0; i < WATER_MAX; ++i)
	{
		for (deque<Effect>::iterator iter = m_Water[i].waterList.begin();
			iter != m_Water[i].waterList.end();
			++iter)
		{
			(*iter).GetSprite()->Alpha(m_Water[i].alpha);
			(*iter).GetSprite()->Rotate(-m_Water[i].angle);
			(*iter).Render();
		}
	}
}

void Terrain::UpdateWater()
{
	// 물 이동
	for (int i = 0; i < WATER_MAX; ++i)
	{
		for (deque<Effect>::iterator iter = m_Water[i].waterList.begin();
			iter != m_Water[i].waterList.end(); ++iter)
		{
			(*iter).SetWorldX((*iter).GetWorldX() + cosf(m_Water[i].angle * 3.141592f / 180.f) * m_Water[i].speed);
			(*iter).SetWorldY((*iter).GetWorldY() + (-sinf(m_Water[i].angle * 3.141592f / 180.f)) * m_Water[i].speed);
		}
	}



	// 물 삭제
	// 부분 물의 끝이 특정 영역을 넘어 가면

	// 부분 물의 마지막 원소
	for (int i = 0; i < WATER_MAX; ++i)
	{
		deque<Effect>::iterator lastWaterIter = m_Water[i].waterList.end() - 1;
		Effect* lastWater = &((*lastWaterIter));

		// 물이 잘리는 위치
		float cuttingX = m_Water[i].x + cosf(m_Water[i].angle * 3.141592f / 180.f) *
			m_Water[i].onceWidth * (m_Water[i].waterCount);
		float cuttingY = m_Water[i].y + (-sinf(m_Water[i].angle * 3.141592f / 180.f)) *
			m_Water[i].onceHeight * (m_Water[i].waterCount);

		if ((m_Water[i].angle < 0 && lastWater->GetWorldX() > cuttingX && lastWater->GetWorldY() > cuttingY) ||
			(m_Water[i].angle > 0 && lastWater->GetWorldX() > cuttingX && lastWater->GetWorldY() < cuttingY))
		{
			// 마지막 요소 제거
			m_Water[i].waterList.erase(lastWaterIter);

			// 처음 위치에 물 생성
			Effect water;
			water.Init("물", Effect::KIND_ONCE);
			water.SetWorldX(m_Water[i].x);
			water.SetWorldY(m_Water[i].y);
			m_Water[i].waterList.push_front(water);
		}
	}
}