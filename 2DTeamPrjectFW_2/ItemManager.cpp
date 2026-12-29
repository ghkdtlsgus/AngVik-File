#include "stdafx.h"
#include "ItemManager.h"


ItemManager::ItemManager ()
{
}


ItemManager::~ItemManager ()
{
}

void ItemManager::Init()
{
}

void ItemManager::Update()
{
	Update_Item();
	Update_Sheep();
	Update_Egg();
}

void ItemManager::Render()
{
	for (int i = 0; i < V_ItemList.size(); i++)
	{
		V_ItemList[i]->Render();
	}
	for (int i = 0; i < V_SheepList.size(); i++)
	{
		V_SheepList[i]->Render();
	}
	for (int i = 0; i < V_EggList.size(); i++)
	{
		V_EggList[i]->Render();
	}

}

void ItemManager::MakeItem(int I_Kind, int I_Element, float x, float y)
{
	Item* item;
	item = new Item;
	item->Init((Item::E_ITEM_KIND)I_Kind, (Item::E_ITEM_ELEMENT)I_Element, x,y);

	V_ItemList.push_back(item);
}

void ItemManager::MakeSheep(bool left)
{
	SOUNDMANAGER->play("¾ç¼ÒÈ¯");
	Sheep *sheep;
	sheep = new Sheep;
	sheep->Init(left);
	V_SheepList.push_back(sheep);
}

void ItemManager::MakeEgg(float x, float y)
{
	EggItem* egg;
	egg = new EggItem;
	egg->Init(x, y);
	V_EggList.push_back(egg);
}

void ItemManager::Update_Item()
{
	for (VI_ItemList = V_ItemList.begin(); VI_ItemList != V_ItemList.end();)
	{
		(*VI_ItemList)->Update();
		(*VI_ItemList)->ThrowBoomerang();
		(*VI_ItemList)->ThrowRance();
		
		//if (!(*VI_ItemList)->GetIsThrowRance() && !(*VI_ItemList)->GetIsThrowBoomerang())
		if ((*VI_ItemList)->GetCollider().RectInRect(PLAYER->GetCollider()) && PLAYER->GetIsDown())
		{
			switch ((*VI_ItemList)->GetItemKind())
			{
			case Item::ITEM_WEAPON:
				SOUNDMANAGER->play("°ËÁÞÀ½");
				if (PLAYER->GetB_Weapon() == nullptr)
				{
					PLAYER->SetB_Weapon(*VI_ItemList);
				}
				else if (PLAYER->GetF_Weapon() == nullptr)
				{
					PLAYER->SetF_Weapon(*VI_ItemList);
				}
				else INVENTORY->GetInventory()->push_back(*VI_ItemList);
				break;
			case Item::ITEM_ARMOR:
				SOUNDMANAGER->play("°©¿ÊÁÞÀ½");
				if (PLAYER->GetArmor() == nullptr)
					PLAYER->SetArmor(*VI_ItemList);
				else INVENTORY->GetInventory()->push_back(*VI_ItemList);
				break;
			case Item::ITEM_HELMET:
				SOUNDMANAGER->play("°©¿ÊÁÞÀ½");
				if (PLAYER->GetHelmet() == nullptr)
					PLAYER->SetHelmet(*VI_ItemList);
				else INVENTORY->GetInventory()->push_back(*VI_ItemList);
				break;
			case Item::ITEM_OILE:
				SOUNDMANAGER->play("¿ÀÀÏÁÞÀ½");
				INVENTORY->GetOileInventory()->push_back(*VI_ItemList);
				break;
			}
			VI_ItemList = V_ItemList.erase(VI_ItemList);
		}
		else if((*VI_ItemList)->IsDestroy())VI_ItemList = V_ItemList.erase(VI_ItemList);
		else  VI_ItemList++;
	}
}

void ItemManager::Update_Sheep()
{
	for (VI_SheepList = V_SheepList.begin(); VI_SheepList != V_SheepList.end(); )
	{
		(*VI_SheepList)->Update();
		//if((*VI_SheepList)->GetCollider()->RectInRect() //¸ðµç ¸ó½ºÅÍ¿Í °¡½Ã Ãæµ¹Ã¼Å© (*VI_SheepList)->Boom()
		//VI_SheepList = V_SheepList.erase(VI_SheepList);
		if ((*VI_SheepList)->GetIsBoom())
		{
			(*VI_SheepList)->Boom();
			if ((*VI_SheepList)->GetCollider().RectInRect(PLAYER->GetCollider()))
				PLAYER->SetAttacked();
			VI_SheepList = V_SheepList.erase(VI_SheepList);
		}
		else VI_SheepList++;
	}
}

void ItemManager::Update_Egg()
{
	for (VI_EggList = V_EggList.begin(); VI_EggList != V_EggList.end(); )
	{
		(*VI_EggList)->Update();
		if ((*VI_EggList)->GetCollider().RectInRect(PLAYER->GetCollider()))
		{
			if (!IsMakeEgg)
			{
				IsMakeEgg = true;
			}
			VI_EggList = V_EggList.erase(VI_EggList);
		}
		else VI_EggList++;
	}
}
