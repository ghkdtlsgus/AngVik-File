#pragma once
#include"Object.h"

struct BirdInfo
{
	// 새좌표 
	float EggX;
	float EggY;
	// 우선순위 넘버
	int Number;
	// 렌더가 되었는가 ?
	bool RenderCheck;
};
class Egg : public Object
{
private:
	typedef vector<BirdInfo> v;
	typedef vector<BirdInfo> ::iterator viter;
private:
	v vEgg;
	viter viEgg;
	BirdInfo _BirdInfo;
private:
	float BirdX;
	float BirdY;
	bool LEFT;
public:
	Egg();
	~Egg();
	void Init();
	void Update();
	void Render();
	void AcquireEgg();
	void DeleteEgg();
	void GetBirdX(float x, float y) { BirdX = x; BirdY = y; }
	int GetEggnum() { return vEgg.size(); }
	void GetLEFT(bool LEFT) { this->LEFT = LEFT; }
};

