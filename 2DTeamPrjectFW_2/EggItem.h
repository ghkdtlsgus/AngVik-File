#pragma once
class EggItem:public Object
{
public:
	EggItem();
	~EggItem();

	void Init(float x,float y);
	void Update();
	void Render();
private:
};

