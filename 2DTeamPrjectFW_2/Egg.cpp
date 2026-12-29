#include "stdafx.h"
#include "Egg.h"


Egg::Egg()
{
}


Egg::~Egg()
{
}

void Egg::Init()
{
	vEgg.clear ();
	LEFT = false;
}

void Egg::Update()
{
	int i = 0;
	viEgg = vEgg.begin();
	for (viEgg; viEgg != vEgg.end();++viEgg)
	{
		if ((*viEgg).Number <4) 
		{
			if (!LEFT) (*viEgg).EggX = BirdX + (4 * i) + 27;
			else (*viEgg).EggX = BirdX + (4 * i) + 18;
			(*viEgg).EggY = BirdY ;
		}
		else if ((*viEgg).Number == 4)
		{
			i = 1;
			if (!LEFT) (*viEgg).EggX = BirdX + (4 * i) + 27;
			else (*viEgg).EggX = BirdX + (4 * i) + 18;
			(*viEgg).EggY = BirdY - 7;
		}
		else if ((*viEgg).Number >4)
		{
			i = 0;
			if ((*viEgg).Number == 6) i = 1;
			if (!LEFT) (*viEgg).EggX = BirdX + (8 * i) + 27;
			else (*viEgg).EggX = BirdX + (8 * i) + 18;
			(*viEgg).EggY = BirdY - 7;
		}
		i++;
	}
}

void Egg::Render()
{
	for (int i = 6; i != 0; i--)
	{
		viEgg = vEgg.begin();
		for (viEgg; viEgg != vEgg.end(); ++viEgg)
		{
			if ( (*viEgg).Number == i)
			{
				//(*viEgg).RenderCheck = true;
				m_WorldX = (*viEgg).EggX;
				m_WorldY = (*viEgg).EggY;
				CAMERA->WorldToScreen(this);
				SPRITEMANAGER->FindSprite("¾Ë")->Render(m_ScreenX, m_ScreenY);

			}
		}
	}
	
}

void Egg::AcquireEgg()
{
	if (vEgg.size() !=6)
	{
		_BirdInfo.RenderCheck = false;
		_BirdInfo.Number = vEgg.size() + 2;
		if (vEgg.size() == 1) _BirdInfo.Number = 1;
		else if (vEgg.size() == 2) _BirdInfo.Number = 3;
		else if (vEgg.size() == 3) _BirdInfo.Number = 4;
		else if (vEgg.size() == 4) _BirdInfo.Number = 5;
		else if (vEgg.size() == 5) _BirdInfo.Number = 6;
		vEgg.push_back(_BirdInfo);
	}
}

void Egg::DeleteEgg()
{
	vEgg.pop_back();
}
