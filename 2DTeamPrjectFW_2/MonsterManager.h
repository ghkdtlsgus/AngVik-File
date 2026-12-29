#pragma once
#include "Monster.h"
#include "Singleton.h"
class MonsterManager : public Singleton<MonsterManager>
{
private:

	map<string, Monster> m_MonsterClone;

	list<Monster> m_vMonster;
	list<Monster>::iterator  m_IterMonster;

public:

	MonsterManager();
	~MonsterManager();
	//몬스터 이름 이미지 가로 세로 
	void MakeMonster(DXSprite sprite, string monsterName, float width, float height);
	
	//way 가 true 일떄 


	void CrateMonster(float x, float y, string enemyName, bool way);
	void CrateMonster(float x, float y, string enemyName);
	Monster GetMonster(string monstername) { return m_MonsterClone.find(monstername)->second; }
	list<Monster>* GetMonsterList() { return &m_vMonster; }

	void Update();
	void Render();
	

};

