#pragma once

class Terrain : public Singleton<Terrain>
{
public:
	struct Background
	{
		DXSprite image;
		float x;
		float y;
	};

	const int WATER_MAX = 2;

	struct Water
	{
		deque<Effect> waterList;
		int waterCount;
		float angle;
		float x, y;
		float onceWidth, onceHeight;
		float alpha;
		float speed;
	};

public:
	Terrain ();
	~Terrain ();

public:
	list<Collider> m_ColliderList;

public:
	list<Collider>* GetTerrainCollider () { return &m_ColliderList; }
	void SetColliderVector ( list<Collider> vCollider ) { m_ColliderList = vCollider; }

public:
	void Init ( DXSprite background, DXSprite totallyTerrain, list<Collider> colliderList );
	void Update ();
	void Render ();
	void BGRender ();
	void TerrainRender ();

	void InitWater ();
	void RenderWater ();
	void UpdateWater ();

private:
	vector<Background> m_vBackground;		// 배경 이미지
	DXSprite m_TotallyTerrain;			    // 통맵 이미지
	float m_Width;
	float m_Height;
	Water m_Water[2];
	DXSprite m_SecretMap;
	Collider m_SecretCollider;
	bool SecretSwitch;
	float SecretCount;
public:
	float GetWidth () { return m_Width; }
	float GetHeight () { return m_Height; }
};

