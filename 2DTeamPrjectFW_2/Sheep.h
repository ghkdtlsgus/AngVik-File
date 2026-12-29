#pragma once
#include "Object.h"
class Sheep :public Object
{
public:
	Sheep();
	~Sheep();

	void Init(bool left);
	void Update();
	void Render();
private:
	float Speed;

	int MoveCount;
	bool IsJump;
	int JumpCount;
	int JumpPower;
	bool IsLeft;
	bool IsBoom;
public:
	int GetMoveCount() { return MoveCount; }
	void Boom();
	void UpdateInGameWorld();
	bool GetIsBoom() { return IsBoom; }
	void SetIsBoom() { IsBoom = true; }
};