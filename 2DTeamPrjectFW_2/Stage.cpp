#include "stdafx.h"
#include "Stage.h"

#include "Obstacle.h"
#include "Terrain.h"
#include "Monster.h"
#include "Item.h"
#include "Bird.h"
#include "Attckbird.h"
Stage::Stage ()
{
}


Stage::~Stage ()
{
	// 테스트
}

void Stage::Init ( Camera * camera, Player * player,
	Terrain * terrain, list<Monster> monsterList,
	list<Effect>* effectList, vector<Item*>* itemList )
{
	SOUNDMANAGER->play ( "Stage BGM" );
	SOUNDMANAGER->stop ( "타이틀배경" );
	switch (((Title*)SCENEMANAGER->FindScene("타이틀"))->GetCharacter())
	{
	case 0://KING
		ITEMMANAGER->MakeItem(0, 3, 750, 368);
		ITEMMANAGER->MakeItem(1, 2, 843, 368);
		ITEMMANAGER->MakeItem(2, 2, 873, 368);
		break;
	case 1://LANCER
		ITEMMANAGER->MakeItem(0, 0, 750, 368);
		ITEMMANAGER->MakeItem(0, 0, 800, 368);
		ITEMMANAGER->MakeItem(1, 1, 873, 368);
		ITEMMANAGER->MakeItem(2, 1, 903, 368);
		break;
	case 2://SHEPHERD
		ITEMMANAGER->MakeItem(0, 2, 750, 368);
		ITEMMANAGER->MakeItem(1, 3, 843, 368);
		ITEMMANAGER->MakeItem(2, 3, 873, 368);
		break;
	case 3://PALADIN
		ITEMMANAGER->MakeItem(0, 1, 750, 368);
		ITEMMANAGER->MakeItem(1, 0, 843, 368);
		ITEMMANAGER->MakeItem(2, 0, 873, 368);
		break;
	case 4://BOTTLER
		ITEMMANAGER->MakeItem(2, 0, 750, 368);
		ITEMMANAGER->MakeItem(3, 0, 843, 368);
		ITEMMANAGER->MakeItem(3, 1, 873, 368);
		ITEMMANAGER->MakeItem(3, 2, 873, 368);
		break;
	case 5://PEASANT
		ITEMMANAGER->MakeItem(0, 3, 750, 368);
		ITEMMANAGER->MakeEgg(843, 368);
		ITEMMANAGER->MakeEgg(863, 368);
		ITEMMANAGER->MakeEgg(883, 368);

		break;
	}

	m_TreasureBox.Init ( 5737, 864 );
	m_Camera = camera;
	m_Player = player;
	m_Terrain = terrain;
	m_MonsterList = monsterList;
	m_EffectList = effectList;
	m_ItemList = itemList;

	// 나무가지 클래스 초기화
	Obstacle _bough;

	if (m_ObstacleList.empty ())
	{
		//함정 2605,435
		_bough.SetTrap ( 3341, 527, 3495, 761 );
		m_ObstacleList.push_back ( _bough );

		_bough.SetTrap ( 2359, 527, 2429, 571 );
		m_ObstacleList.push_back ( _bough );

		_bough.SetTrap ( 2702, 780, 2807, 805 );
		m_ObstacleList.push_back ( _bough );

		_bough.SetTrap ( 3884, 340, 3942, 370 );
		m_ObstacleList.push_back ( _bough );

		_bough.SetTrap ( 4678, 891, 4713, 905 );
		m_ObstacleList.push_back ( _bough );

		_bough.SetTrap ( 5195, 803, 5249, 822 );
		m_ObstacleList.push_back ( _bough );

		_bough.SetTrap ( 5316, 751, 5340, 767 );
		m_ObstacleList.push_back ( _bough );

		_bough.SetTrap ( 3213, 748, 3272, 772 );
		m_ObstacleList.push_back ( _bough );

		//_bough.SetTrap ( 3339, 747, 495, 772 );
		//m_ObstacleList.push_back ( _bough );

		//함정 2605,435
		_bough.SetTrap ( 967, 439, 1002, 456 );
		m_ObstacleList.push_back ( _bough );

		//함정 2605,435
		_bough.SetTrap ( 2240, 442, 2279, 474 );
		m_ObstacleList.push_back ( _bough );

		//함정 2605,435
		_bough.SetTrap ( 1551, 703, 1638, 721 );
		m_ObstacleList.push_back ( _bough );
		//나무가지 2605,435
		_bough.Setupbough ( 2605, 435, true );
		m_ObstacleList.push_back ( _bough );
		//나무가지 2710 ,415
		_bough.Setupbough ( 2710, 415, false );
		m_ObstacleList.push_back ( _bough );
		//나무가지 2710,525
		_bough.Setupbough ( 2710, 525, false );
		m_ObstacleList.push_back ( _bough );

		_bough.Setupbough ( 2842, 478, true );
		m_ObstacleList.push_back ( _bough );
		_bough.Setupbough ( 2840, 598, true );
		m_ObstacleList.push_back ( _bough );

		_bough.Setupbough ( 3445, 557, true );
		m_ObstacleList.push_back ( _bough );

		_bough.Setupbough ( 3330, 472, false );
		m_ObstacleList.push_back ( _bough );

		_bough.Setupbough ( 3445, 380, true );
		m_ObstacleList.push_back ( _bough );

		_bough.Setupbough ( 3362, 318, false );
		m_ObstacleList.push_back ( _bough );

		_bough.Setupbough ( 3330, 639, false );
		m_ObstacleList.push_back ( _bough );
	}

}

void Stage::Update ()
{
	// 지형 업데이트
	m_Terrain->Update ();

	// 플레이어 업데이트
	if (m_Player)
		m_Player->Update ();

	// 보물상자 업데이트
	m_TreasureBox.Update ();

	// 새 업데이트
	Bird::GetInst ()->Update ();

	// 몬스터 업데이트
	for (list<Monster>::iterator iter = m_MonsterList.begin ();
		iter != m_MonsterList.end ();)
	{
		if (( *iter ).IsDestroy ())
		{
			iter = m_MonsterList.erase ( iter );
		}
		else
		{
			if (Clipping(&(*iter)))
			{
				( *iter ).Update ();
			}
			++iter;
		}
	}

	// 이펙트 업데이트
	if (m_EffectList)
	{
		for (list<Effect>::iterator iter = m_EffectList->begin ();
			iter != m_EffectList->end ();)
		{
			if (( *iter ).IsDestroy ())
			{
				iter = m_EffectList->erase ( iter );
			}
			else
			{
				( *iter ).Update ();
				++iter;
			}
		}
	}

	// 장애물 업데이트
	
		for (list<Obstacle>::iterator iter = m_ObstacleList.begin ();
			iter != m_ObstacleList.end (); ++iter)
		{
				( *iter ).Update ();
		}
	

	// 아이템 업데이트
	ITEMMANAGER->Update ();
	
	// 카메라 업데이트
	if (m_Camera)
		m_Camera->Update ();
}

void Stage::Render ()
{	
	// 보물상자 그리기
	
	// 배경 그리기
	if (m_Terrain)
		m_Terrain->BGRender ();

	// 플레이어 그리기
	if (m_Player)
		m_Player->Render ();

	// 물 그리기
	if (m_Terrain)
		m_Terrain->RenderWater ();

	// 지형 그리기
	if (m_Terrain)
		m_Terrain->TerrainRender ();
	m_TreasureBox.Render();
	// 컬라이더 그리기
	if (m_Terrain)
		m_Terrain->Render ();




	// 몬스터 그리기
	for (list<Monster>::iterator iter = m_MonsterList.begin ();
		iter != m_MonsterList.end ();)
	{
		( *iter ).Render ();
		++iter;
	}

	// 새 그리기
	Bird::GetInst ()->Render ();

	// 이펙트 그리기
	if (m_EffectList)
	{
		for (list<Effect>::iterator iter = m_EffectList->begin ();
			iter != m_EffectList->end ();)
		{
			( *iter ).Render ();
			++iter;
		}
	}

	// 장애물 그리기
	
		for (list<Obstacle>::iterator iter = m_ObstacleList.begin ();
			iter != m_ObstacleList.end (); ++iter)
		{
			( *iter ).Render ();
		}

	ITEMMANAGER->Render ();

	// 인벤토리 그리기
	PLAYER->RenderInvetory ();
}

bool Stage::Clipping (Object* object)
{
	return abs ( getDistance ( PLAYER->GetWorldX (), PLAYER->GetWorldY (),
		object->GetWorldX (), object->GetWorldY () ) ) < CLIPPING_DIST;
}
