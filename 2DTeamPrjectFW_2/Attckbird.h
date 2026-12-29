#pragma once
#include "Object.h"
#define PI 3.141592654f
#define PI2 (PI * 2)
struct Info
{
	POINT xy;
	POINT savexy;
	int timer;
	float r;
	float angle;
	bool LEFT;
	Collider m_Collider;
};
class Attckbird : public Object, public Singleton<Attckbird>
{
private:
	typedef vector<Info> vAttbirdInfo;
	typedef vector<Info> ::iterator viAttbirdInfo;
private:
	vAttbirdInfo vAttbird;
	viAttbirdInfo viAttbird;
	Info _Info;
private:
	float worldX_bird, worldY_bird;
	bool is_Colir;
public:
	Attckbird ();
	~Attckbird ();
	void Init ();
	void Update ();
	void Render ();
	void Getbird_worldX ( float x ) { worldX_bird = x; }
	void Getbird_worldY ( float y ) { worldY_bird = y; }
	void SetupAttbird ();
	float getDistance ( float startX, float startY, float endX, float endY )
	{
		float x = endX - startX;
		float y = endY - startY;

		return abs ( sqrtf ( x * x + y * y ) );
	}
	float getAngle ( float startX, float startY, float endX, float endY )
	{
		float x = endX - startX;
		float y = endY - startY;
		float distance = sqrtf ( x * x + y * y );
		float angle = atan2 ( y, x );

		return angle;
	}
	vector<Info>* GetAttbirdlist () { return &vAttbird; }
};

