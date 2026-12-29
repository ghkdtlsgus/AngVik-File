#pragma once
#include "Object.h"
#include "Greenbullet.h"
#include "Egg.h"

#include "Attckbird.h"
class Monster : public Object
{
private:
	enum State// 원숭이 상태값
	{
		LEFTMOVE = 0,
		RIGHTMOVE,
		DIE,
		LEFTATK,
		RIGHTATK,
		ATK,
		STOP
		// 죽었을떄 

	};

	Greenbullet m_Greenbullet;
	Attckbird m_Attckbird;
	int mongkylife = 0;
	State m_state;
	int    m_HP;
	float  m_Speed;
	string m_Name;
	int    m_Atk;
	int m_AtkCount;
	bool m_Fly;
	float Gravity = 0;
	Collider Range;
	int count = 0;
	float m_Accel;
	int num;
	float screenX, screenY;
	float setX, setY;
	DXSprite m_AtkSprite;
	DXSprite m_woodImage;

	int Lifecount = 0;
	int woodLEFT = 0;
	int woodRIGHT = 0;
	bool fishJump;
	Collider fish1;
	Collider fish2;
	Collider fishEnd;
	list<Collider>* terrainList;
	list<Collider>* item;
	int m_Randem = 0;
	Egg egg;
	//jump 찬욱이형이 할것
	

	bool IsShieldOn;  //쉴드켜져있냐?  렌더 깜빡임
	int ShieldTimeCount;
	bool IsShieldTime; //무적이냐?
public:

	Monster ();
	~Monster ();

	void Init ( DXSprite sprite, string monsterName, float width, float height );
	bool m_Way;

	void Update ();
	void Render ();

	void setWay ( bool way ) { m_Way = way; }

	void MoveMongky ();
	void MoveTongky ();
	void MovePlent ();
	void MoveWood ();
	void MoveTurtle ();
	void MoveLittleMan ();
	void MoveLderTurtle ();
	void MoveFish ();
	void MoveBull ();
	void MoveBoss3 ();
	void MoveBoss ();
	void MoveBoss2 ();
	void UpdateInGameWorld ();
	void DieEeffte (); // 죽엇을떄 아이템 생성도 해준다 
	void Playercollision (); //플레이어 하고 충돌 

	void Shield ();
	void DownHp () { m_HP--; }
	void SetIsShieldTime () { IsShieldTime = true; }
};

