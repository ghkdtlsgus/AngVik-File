#include "stdafx.h"
#include "MonsterManager.h"


MonsterManager::MonsterManager()
{
}


MonsterManager::~MonsterManager()
{
}



void MonsterManager::MakeMonster(DXSprite sprite, string monsterName, float width, float height)
{
	Monster monster;
	monster.Init(sprite, monsterName, width, height);

	m_MonsterClone.insert(make_pair(monsterName, monster));

}




void MonsterManager::CrateMonster(float x, float y, string enemyName, bool way)
{
	Monster monster = GetMonster(enemyName);
	monster.setWay(way);
	monster.SetWorldX(x);
	monster.SetWorldY(y);
	m_vMonster.push_back(monster);
}

void MonsterManager::CrateMonster(float x, float y, string enemyName)
{
	Monster monster = GetMonster(enemyName);

	monster.SetWorldX(x);
	monster.SetWorldY(y);
	monster.SetIsShieldTime ();
	m_vMonster.push_back(monster);
}

void MonsterManager::Update()
{
	for (m_IterMonster = m_vMonster.begin(); m_IterMonster != m_vMonster.end(); )
	{
		if (m_IterMonster->IsDestroy())
		{
			m_IterMonster = m_vMonster.erase(m_IterMonster);
		}
		else
		{
			m_IterMonster->Update ();
			m_IterMonster++;
		}
	}
	
}

void MonsterManager::Render()
{
	for (m_IterMonster = m_vMonster.begin(); m_IterMonster != m_vMonster.end(); m_IterMonster++)
	{
		m_IterMonster->Render();
	}
}
