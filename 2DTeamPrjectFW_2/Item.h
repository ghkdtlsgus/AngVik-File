#pragma once
#include "Object.h"
class Item :public Object
{
public:
	enum E_ITEM_KIND
	{
		ITEM_WEAPON = 0,
		ITEM_HELMET,
		ITEM_ARMOR,
		ITEM_OILE
	};
	enum E_ITEM_ELEMENT
	{
		ITEM_IRON = 0,
		ITEM_ICE,
		ITEM_SHEEP,
		ITEM_GOLD
	};

public:
	Item ();
	~Item ();

	void Init ( E_ITEM_KIND I_KIND, E_ITEM_ELEMENT I_ELEMENT, float x, float y );
	void Update ();
	void Render ();
public:
	void ItemElemetSetting ();
	void ThrowRance ();  //창던지기
	void ThrowBoomerang (); //부메랑 던지기
private:
	E_ITEM_KIND m_ITEM_KIND;
	E_ITEM_ELEMENT m_ITEM_ELEMENT;

	int AttackCount;

	bool IsThrowRance;
	bool IsThrowBoomerang;
	bool ThrowLeft;
	float ThrowSpeed;
	int AttackTimeCount;
public:  //get  set
	E_ITEM_KIND GetItemKind () { return m_ITEM_KIND; }
	int GetItemElement ()
	{//NONE=0,SWORD,LANCE,WAND,BOOMERANG
		switch (int ( m_ITEM_ELEMENT ))
		{
		case 0:return 2;
		case 1:return 4;
		case 2:return 3;
		case 3:return 1;
		}
	}
	E_ITEM_ELEMENT GetItemElementToEnum () { return m_ITEM_ELEMENT; }
	void SetItemElement ( E_ITEM_ELEMENT Element )
	{
		m_ITEM_ELEMENT = Element;
	}
	int GetAttackCount () { return AttackCount; }
	void SetAttackCount () { AttackCount--; }
	void SetThrowLeft ( bool Left ) { ThrowLeft = Left; }
	void SetThrowLance ( bool Isthrow ) { IsThrowRance = Isthrow; }
	void SetThrowBoomerang ( bool Isthrow ) { IsThrowBoomerang = Isthrow; }
	bool GetIsThrowRance() { return IsThrowRance; }
	bool GetIsThrowBoomerang() { return IsThrowBoomerang; }
	void SetAttackTimeCount () { AttackTimeCount = 50; }
};

