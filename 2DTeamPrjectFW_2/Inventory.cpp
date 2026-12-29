#include "stdafx.h"
#include "Inventory.h"

Inventory::Inventory ()	:
	m_isOnceInit(false)
{
}

Inventory::~Inventory ()
{
}

void Inventory::Init ()
{
	if (!m_isOnceInit)
	{
		I_TopSlot = SPRITEMANAGER->InsertSpriteData ( "챗헤드" );
		I_UnderSlot = SPRITEMANAGER->InsertSpriteData ( "챗헤드" );
		I_SelectBar = SPRITEMANAGER->InsertSpriteData ( "챗셀렉" );

		m_isOnceInit = true;
	}

	I_UnderSlot.SetFixSize ( 122, 40 );
	I_TopSlot.SetFixSize ( 122, 40 );
	I_SelectBar.SetFixSize ( 120, 40 );
	for (int i = 0; i < 20; i++)
	{
		invenSlot[i].Init ();
		invenSlot[i].GetSprite ()->SetFixSize ( 120, 40 );
	}
	SelectBarNum = 2;
	SelectSize = 2;
	E_Menu = OFF;
}

void Inventory::Update ()
{
	ScreanX = PLAYER->GetScreanX () + 50;
	ScreanY = PLAYER->GetScreanY () + 150;
	if (E_Menu == OFF)PLAYER->SetState ();
	if (KEYMANAGER->isOnceKeyDown ( 'A' ) || KEYMANAGER->isOnceKeyDown ( 'S' ))
	{
		switch (E_Menu)
		{
		case MAIN:
			switch (SelectBarNum)
			{
			case 0:E_Menu = OFF;
				break;
			case 1:E_Menu = OILS;
				SelectBarNum = SelectSize = V_OileInvenroty.size ();
				break;
			case 2:E_Menu = ITEM;
				SelectBarNum = SelectSize = V_Inventory.size ();
				break;
			}
			break;
		case ITEM:
			switch (SelectBarNum)
			{
			case 0:E_Menu = MAIN;
				SelectBarNum = SelectSize = 2;
				break;
			default:
				//아이템 선택시 몇번째 아이템인지 번호를 저장
				SelectItemNum = SelectBarNum - 1;
				if (V_Inventory[SelectItemNum]->GetItemKind () == Item::E_ITEM_KIND::ITEM_WEAPON)
				{
					E_Menu = SETWEAPON;
					SelectBarNum = SelectSize = 3;
				}
				else
				{
					E_Menu = SETARMOR;
					SelectBarNum = SelectSize = 2;
				}
				break;
			}
			break;
		case SETWEAPON:
			switch (SelectBarNum)
			{
			case 0:E_Menu = ITEM;
				SelectBarNum = SelectSize = V_Inventory.size ();
				break;
			case 1: //아이템 드랍
				V_Inventory[SelectItemNum]->SetWorldX ( PLAYER->GetWorldX () );
				V_Inventory[SelectItemNum]->SetWorldY ( PLAYER->GetWorldY () - 50 );
				ITEMMANAGER->GetItemList ()->push_back ( *( V_Inventory.begin () + SelectItemNum ) );
				V_Inventory.erase ( V_Inventory.begin () + SelectItemNum );
				E_Menu = OFF;
				break;
			case 2://프론트아이템과교체
				Item* item;
				item = new Item;
				item = V_Inventory[SelectItemNum];
				if (PLAYER->GetF_Weapon () != nullptr)
				{
					V_Inventory.push_back ( PLAYER->GetF_Weapon () );
				}
				PLAYER->SetF_Weapon ( item );
				V_Inventory.erase ( V_Inventory.begin () + SelectItemNum );
				E_Menu = OFF;
				break;
			case 3://백아이템과 교체
				Item* item3;
				item3 = new Item;
				item3 = V_Inventory[SelectItemNum];
				if (PLAYER->GetB_Weapon () != nullptr)
				{
					V_Inventory.push_back ( PLAYER->GetB_Weapon () );
				}
				PLAYER->SetB_Weapon ( item3 );
				V_Inventory.erase ( V_Inventory.begin () + SelectItemNum );
				E_Menu = OFF;
				break;
			}
			break;
		case SETARMOR:
			switch (SelectBarNum)
			{
			case 0:E_Menu = ITEM;
				SelectBarNum = SelectSize = V_Inventory.size ();
				break;
			case 1: //아이템 드랍
				V_Inventory[SelectItemNum]->SetWorldX ( PLAYER->GetWorldX () );
				V_Inventory[SelectItemNum]->SetWorldY ( PLAYER->GetWorldY () - 50 );
				ITEMMANAGER->GetItemList ()->push_back ( *( V_Inventory.begin () + SelectItemNum ) );
				V_Inventory.erase ( V_Inventory.begin () + SelectItemNum );
				E_Menu = OFF;
				break;
			case 2://갑옷인지 헬멧인지 확인후 교체
				Item* _item;
				_item = new Item;
				_item = V_Inventory[SelectItemNum];
				if (V_Inventory[SelectItemNum]->GetItemKind () == Item::E_ITEM_KIND::ITEM_ARMOR)
				{
					if (PLAYER->GetArmor () != nullptr)
					{
						V_Inventory.push_back ( PLAYER->GetArmor () );
					}
					PLAYER->SetArmor ( _item );
				}
				else if (V_Inventory[SelectItemNum]->GetItemKind () == Item::E_ITEM_KIND::ITEM_HELMET)
				{
					if (PLAYER->GetHelmet () != nullptr)
					{
						V_Inventory.push_back ( PLAYER->GetHelmet () );
					}
					PLAYER->SetHelmet ( _item );
				}
				V_Inventory.erase ( V_Inventory.begin () + SelectItemNum );
				E_Menu = OFF;
				break;
			}
			break;
		case OILS:
			HelmetNum = ArmorNum = F_WeaponNum = B_WeaponNum = 0;
			switch (SelectBarNum)
			{
			case 0:E_Menu = MAIN;
				SelectBarNum = SelectSize = 2;
				break;
			default:
				int Count = V_Inventory.size ();
				if (PLAYER->GetHelmet () != nullptr)
				{
					Count++;
					HelmetNum = Count;
				}
				if (PLAYER->GetArmor () != nullptr)
				{
					Count++;
					ArmorNum = Count;
				}
				if (PLAYER->GetF_Weapon () != nullptr)
				{
					Count++;
					F_WeaponNum = Count;
				}
				if (PLAYER->GetB_Weapon () != nullptr)
				{
					Count++;
					B_WeaponNum = Count;
				}
				SelectItemNum = SelectBarNum - 1;
				E_Menu = APPLY;
				SelectBarNum = SelectSize = Count;
				break;
			}
			break;
		case APPLY:
			switch (SelectBarNum)
			{
			case 0:E_Menu = MAIN;
				SelectBarNum = SelectSize = 2;
				break;
			default:
				if (SelectBarNum <= V_Inventory.size ())
				{
					V_Inventory[SelectBarNum - 1]->SetItemElement ( V_OileInvenroty[SelectItemNum]->GetItemElementToEnum () );
					V_Inventory[SelectBarNum - 1]->ItemElemetSetting ();
				}
				else if (SelectBarNum == HelmetNum)
				{
					PLAYER->GetHelmet ()->SetItemElement ( V_OileInvenroty[SelectItemNum]->GetItemElementToEnum () );
					PLAYER->GetHelmet ()->ItemElemetSetting ();
				}
				else if (SelectBarNum == ArmorNum)
				{
					PLAYER->GetArmor ()->SetItemElement ( V_OileInvenroty[SelectItemNum]->GetItemElementToEnum () );
					PLAYER->GetArmor ()->ItemElemetSetting ();
				}
				else if (SelectBarNum == F_WeaponNum)
				{
					PLAYER->GetF_Weapon ()->SetItemElement ( V_OileInvenroty[SelectItemNum]->GetItemElementToEnum () );
					PLAYER->GetF_Weapon ()->ItemElemetSetting ();
				}
				else if (SelectBarNum == B_WeaponNum)
				{
					PLAYER->GetB_Weapon ()->SetItemElement ( V_OileInvenroty[SelectItemNum]->GetItemElementToEnum () );
					PLAYER->GetB_Weapon ()->ItemElemetSetting ();
				}
				V_OileInvenroty.erase ( V_OileInvenroty.begin () + SelectItemNum );
				E_Menu = OFF;
				break;
			}
			break;
		}

	}
	if (KEYMANAGER->isOnceKeyDown ( VK_UP ))
	{
		SelectBarNum++;
		if (SelectSize < SelectBarNum)
			SelectBarNum = 0;
	}
	if (KEYMANAGER->isOnceKeyDown ( VK_DOWN ))
	{
		SelectBarNum--;
		if (0 > SelectBarNum)
			SelectBarNum = SelectSize;
	}
}

void Inventory::Render ()
{
	I_UnderSlot.Render ( ScreanX - 1, ScreanY );
	I_TopSlot.Render ( ScreanX - 1, ScreanY - 40 - 30 * SelectSize );
	switch (E_Menu)
	{
	case MAIN:
		for (int i = 0; i < SelectSize; i++)
		{
			invenSlot[i].Render ( ScreanX, ScreanY - 30 - 30 * i );
		}
		I_SelectBar.Render ( ScreanX + 30, ScreanY - 30 * SelectBarNum );
		DXAPP->DrawDXText ( ScreanX + 25, ScreanY, "CLose" );
		DXAPP->DrawDXText ( ScreanX + 25, ScreanY - 30, "Oile" );
		DXAPP->DrawDXText ( ScreanX + 25, ScreanY - 60, "Item" );
		DXAPP->DrawDXText ( ScreanX + 25, ScreanY - 35 - 30 * SelectSize, "What?" );
		break;
	case ITEM:
		for (int i = 0; i < SelectSize; i++)
		{
			invenSlot[i].Render ( ScreanX, ScreanY - 30 - 30 * i );
		}
		I_SelectBar.Render ( ScreanX + 30, ScreanY - 30 * SelectBarNum );
		for (int i = 0; i < SelectSize; i++)
		{
			if (V_Inventory[i]->GetItemKind () == Item::E_ITEM_KIND::ITEM_WEAPON)
			{
				V_Inventory[i]->GetSprite ()->Rotate ( 0 );
				V_Inventory[i]->GetSprite ()->Render ( ScreanX, ScreanY - 30 - 30 * i );
			}
			else V_Inventory[i]->GetSprite ()->Render ( ScreanX + 40, ScreanY - 30 - 30 * i );
		}
		DXAPP->DrawDXText ( ScreanX + 25, ScreanY, "Back" );
		DXAPP->DrawDXText ( ScreanX + 25, ScreanY - 35 - 30 * SelectSize, "Items" );
		break;
	case SETWEAPON:
		for (int i = 0; i < SelectSize; i++)
		{
			invenSlot[i].Render ( ScreanX, ScreanY - 30 - 30 * i );
		}
		I_SelectBar.Render ( ScreanX + 30, ScreanY - 30 * SelectBarNum );
		V_Inventory[SelectItemNum]->GetSprite ()->Render ( ScreanX, ScreanY - 35 - 30 * SelectSize );
		DXAPP->DrawDXText ( ScreanX + 25, ScreanY, "Back" );
		DXAPP->DrawDXText ( ScreanX + 25, ScreanY - 30, "Drop" );
		DXAPP->DrawDXText ( ScreanX + 10, ScreanY - 60, "Front H." );
		DXAPP->DrawDXText ( ScreanX + 10, ScreanY - 90, "Back H." );

		break;
	case SETARMOR:
		for (int i = 0; i < SelectSize; i++)
		{
			invenSlot[i].Render ( ScreanX, ScreanY - 30 - 30 * i );
		}
		I_SelectBar.Render ( ScreanX + 30, ScreanY - 30 * SelectBarNum );
		V_Inventory[SelectItemNum]->GetSprite ()->Render ( ScreanX + 40, ScreanY - 35 - 30 * SelectSize );
		DXAPP->DrawDXText ( ScreanX + 25, ScreanY, "Back" );
		DXAPP->DrawDXText ( ScreanX + 25, ScreanY - 30, "Drop" );
		DXAPP->DrawDXText ( ScreanX + 20, ScreanY - 60, "Equip" );
		break;
	case OILS:
		for (int i = 0; i < SelectSize; i++)
		{
			invenSlot[i].Render ( ScreanX, ScreanY - 30 - 30 * i );
		}
		I_SelectBar.Render ( ScreanX + 30, ScreanY - 30 * SelectBarNum );
		for (int i = 0; i < SelectSize; i++)
		{
			V_OileInvenroty[i]->GetSprite ()->Render ( ScreanX + 45, ScreanY - 30 - 30 * i );
		}
		DXAPP->DrawDXText ( ScreanX + 25, ScreanY, "Back" );
		DXAPP->DrawDXText ( ScreanX + 25, ScreanY - 35 - 30 * SelectSize, "Oils" );
		break;
	case APPLY:
		for (int i = 0; i < SelectSize; i++)
		{
			invenSlot[i].Render ( ScreanX, ScreanY - 30 - 30 * i );
		}
		I_SelectBar.Render ( ScreanX + 30, ScreanY - 30 * SelectBarNum );
		V_OileInvenroty[SelectItemNum]->GetSprite ()->Render ( ScreanX + 80, ScreanY - 30 - 30 * SelectSize );
		for (int i = 0; i < V_Inventory.size (); i++)
		{
			if (V_Inventory[i]->GetItemKind () == Item::E_ITEM_KIND::ITEM_WEAPON)
				V_Inventory[i]->GetSprite ()->Render ( ScreanX, ScreanY - 30 - 30 * i );
			else
			{
				V_Inventory[i]->GetSprite ()->Rotate ( 0 );
				V_Inventory[i]->GetSprite ()->Render ( ScreanX + 40, ScreanY - 30 - 30 * i );
			}
		}
		if (HelmetNum != 0)
		{
			DXSprite sprite = *PLAYER->GetHelmet ()->GetSprite ();
			sprite.Render ( ScreanX + 45, ScreanY - 30 * HelmetNum );
		}
		if (ArmorNum != 0)
		{
			DXSprite sprite = *PLAYER->GetArmor ()->GetSprite ();
			sprite.Render ( ScreanX + 45, ScreanY - 30 * ArmorNum );
		}
		if (F_WeaponNum != 0)
		{
			DXSprite sprite = *PLAYER->GetF_Weapon ()->GetSprite ();
			sprite.Rotate ( 0 );
			sprite.Render ( ScreanX, ScreanY - 30 * F_WeaponNum );
		}
		if (B_WeaponNum != 0)
		{
			DXSprite sprite = *PLAYER->GetB_Weapon ()->GetSprite ();
			sprite.Rotate ( 0 );
			sprite.Render ( ScreanX, ScreanY - 30 * B_WeaponNum );
		}
		DXAPP->DrawDXText ( ScreanX + 25, ScreanY, "Back" );
		DXAPP->DrawDXText ( ScreanX + 25, ScreanY - 35 - 30 * SelectSize, "Apply" );
		break;
	}
}
