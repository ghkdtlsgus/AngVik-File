#pragma once
#include "Item.h"
#include "Sheep.h"
#include "EggItem.h"
#include "Bird.h"
class ItemManager : public Singleton<ItemManager>
{
public:
	ItemManager ();
	~ItemManager ();

	void Init();
	void Update();
	void Render();
public:
	void MakeItem(int I_Kind,int I_Element, float x, float y);
	void MakeSheep(bool left);
	void MakeEgg(float x,float y);
	void Update_Item();
	void Update_Sheep();
	void Update_Egg();
	vector<Item*>* GetItemList() { return &V_ItemList; }
	vector<Sheep*>* GetSheepList() { return &V_SheepList; }
	vector<EggItem*>* GetEggList() { return &V_EggList; }
	bool GetIsMakeEgg() {return IsMakeEgg;}
	void SetIsMakeEgg() { IsMakeEgg = false; }
private:
	bool IsMakeEgg;
	vector<Item*> V_ItemList;  //
	vector<Item*>::iterator VI_ItemList;

	vector<Sheep*> V_SheepList;
	vector<Sheep*>::iterator VI_SheepList;

	vector<EggItem*> V_EggList;
	vector<EggItem*>::iterator VI_EggList;
};

