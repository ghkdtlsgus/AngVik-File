#pragma once
#include "Object.h"
#include "Attckbird.h"
#include "Egg.h"
#include "Singleton.h"
#define PI 3.141592654f
#define PI2 (PI * 2)
struct InfoXY
{
	float BirdX;
	float BirdY;
};
class Bird : public Object, public Singleton<Bird>
{
private:
	vector<InfoXY> vBird;
	vector<InfoXY> ::iterator viBird;
private:
	//클래스 생성 
	Attckbird _Attckbird;
	Egg _Egg;

	//구조체 생성
	InfoXY _BirdXY;
private:
	//변수 
	float timer;
	float starttimer;
	bool Left;
	int savesize;
	int UpDowntimer;
	float UpDownSpeed;
	bool Bird_useW;
public:
	Bird ();
	~Bird ();
	void Init ();
	void Update ();
	void Render ();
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
	Egg* GetEgg() { return &_Egg; }
};

