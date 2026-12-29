#pragma once
#include "Object.h"
#include "Singleton.h"
class Greenbullet : public Object
{
private:
	struct tagGbullet
	{
		RECT rc;
		float speed;
		float X, Y;
		float Angle;
		int Range;
		float fireX, fireY;
		float degreeX, degreeY;
		float degreeX2, degreeY2;
		Collider collider;
		Collider Collider2;
		float degree;
		float degree2;
		DXSprite gbullet;

	};
	struct tagBoomerang
	{
		RECT rc;
		float speed;
		float X, Y;
		float Angle;
		int Range;
		float fireX, fireY;
		float  MoveX, MoveY;
		bool Return; // 되돌아 오는지 확인
		Collider collider;
		Collider collider2;
		DXSprite image;
		float imageAngle;

	};

	list<Collider>* terrainList;
	vector<tagGbullet> m_vgbullet;
	vector<tagGbullet>::iterator m_Itergbullet;

	vector<tagGbullet> m_vBossbullet;
	vector<tagGbullet>::iterator m_IterBossbullet;

	vector<tagBoomerang> m_vBoomerang;
	vector<tagBoomerang>::iterator m_IterBoomerang;



public:

	Greenbullet ();
	~Greenbullet ();

	void init ();
	void release ();
	void Update ();
	void Render ();
	void fireGbullet ( float startX, float startY, float EndX, float EndY );
	void fireGbulletRange ( float startX, float startY, float EndX, float EndY, int Range );

	void fireBossbulletRange ( float startX, float startY, float EndX, float EndY );

	void GbulletMove ();
	void MoveBoss ();

	void fireBoomerang ( float startX, float startY, float EndX, float EndY );
	void MoveBoomerang ( float EndX, float EndY );
};
