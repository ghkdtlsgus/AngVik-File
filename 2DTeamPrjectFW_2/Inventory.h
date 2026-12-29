#pragma once
#include "InvenSlot.h"
class Inventory :public Singleton<Inventory>
{
public:
	enum E_MENU
	{
		OFF = 0, MAIN, ITEM, SETWEAPON, SETARMOR, OILS, APPLY
	};

	Inventory ();
	~Inventory ();

	void Init ();
	void Update ();
	void Render ();
public:
	vector <Item*>* GetInventory () { return &V_Inventory; }
	vector <Item*>* GetOileInventory () { return &V_OileInvenroty; }
private:
	DXSprite I_TopSlot;
	DXSprite I_UnderSlot;
	DXSprite I_SelectBar;

	E_MENU E_Menu;
	InvenSlot invenSlot[20];  //인벤토리의 아이템 갯수가 20개넘으면 펑
	vector <Item*> V_Inventory;  //인벤토리
	vector <Item*> V_OileInvenroty; //오일인벤토리

									//오일 적용하기 위한 착용중인 아이템 번호값
	int HelmetNum;
	int ArmorNum;
	int F_WeaponNum;
	int B_WeaponNum;

	float ScreanX;
	float ScreanY;
	int SelectBarNum;
	int SelectSize;
	int SelectItemNum;

	bool m_isOnceInit;
public:
	E_MENU GetMenu () { return E_Menu; }
	void SetMenu ( E_MENU Case ) { E_Menu = Case; }
	void SetSelectSize () { SelectBarNum = SelectSize = 2; }
};


