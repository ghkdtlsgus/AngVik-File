#pragma once

class Player;
class Terrain;
class Monster;
class Effect;
class Obstacle;
class Item;
class Title;
#include "TreasureBox.h"
#include "Singleton.h"
#include "Obstacle.h"

class Stage : public Singleton<Stage>
{
public:
	const float CLIPPING_DIST = 700;

public:
	Stage ();
	~Stage ();

public:
	Camera*			  m_Camera;
	Player*			  m_Player;
	Terrain*		  m_Terrain;
	list<Effect>*     m_EffectList;
	list<Obstacle>    m_ObstacleList;
	vector<Item*>*	  m_ItemList;
	TreasureBox		  m_TreasureBox;
	list<Monster>    m_MonsterList;

public:
	Terrain* GetTerrain () { return m_Terrain; }
	list<Monster>* GetMonsterList () { return &m_MonsterList; }

public:
	void Init ( Camera* camera,
		Player* player, 
		Terrain* terrain, list<Monster> monsterList,
		list<Effect>* effectList, vector<Item*>* itemList);

	void Update ();
	void Render ();

	bool Clipping (Object* object);
};

