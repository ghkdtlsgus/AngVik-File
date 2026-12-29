#pragma once
#include "Singleton.h"
class MapEditor :
	public Singleton<MapEditor>
{
public:
	enum PIXEL_KIND
	{
		PIXEL_NONE,
		PIXEL_TILE,
		PIXEL_COLLISION,
	};
	struct Pixel
	{
		int x;
		int y;
		PIXEL_KIND pixelKind;
	};
public:
	MapEditor ();
	~MapEditor ();

public:
	void Update ();
	void Render ();

public:
	void LoadCollisionMap ( string path, int width, int height );
	void WriteGameMap ();
	void LeadGameMap ();

public:
	vector<PIXEL_KIND> m_vPixel;
	UINT m_Width;
	UINT m_Height;
};

