#pragma once

class Object;

struct DXRECT
{
	float left;
	float top;
	float right;
	float bottom;
};

class Collider
{
public:
	static bool m_isRendering;

public:
	enum COLLIDER_TYPE
	{
		TYPE_RECT,
		TYPE_LINE,
		TYPE_WOOD
	};
	enum COLLIDER_COLOR
	{
		COLOR_RED,
		COLOR_BLUE,
		COLOR_GREEN,
	};

public:
	Collider ();
	~Collider ();

public:
	void InitLine ( float px1, float py1, float px2, float py2 );
	void InitPixel ( float x, float y, COLLIDER_COLOR );
	void InitRectType ( float left, float top, int right, int bottom, COLLIDER_COLOR color );
	void Init ( float x, float y, int width, int height, COLLIDER_COLOR color = COLOR_RED );
	void Update ();
	void Update ( float x, float y );
	void Render ();

public:
	// 충돌 활성화
	void Enable ();

	// 충돌 비활성화
	void Disable ();

	// 마우스 충돌
	BOOL PtInRect ();

	// 라인 충돌
	bool LineInRect ( Collider collider );

	// 픽셀 충돌
	bool PixelOnRect ( Collider pixel );

	bool RectInRect ( Collider collider );
	// 측면 충돌 검사
	bool RectInRectSide ( Collider rc );

	// 상단 충돌 검사
	bool RectOnRect ( Collider collider );

	// 측면 충돌 처리
	void HandingRectSide ( Object* object );

	// 상단 충돌 처리
	void HandingRectTop ( Object* object );

	//은호표 충돌체크 착지할때
	bool RectLandingRect ( Collider* collider, float Width, float Height, float GravityPlus );

	//렉트 위에있나 체크
	bool RectOntheRect ( Collider* collider, float Width );

	bool RectOnRectObstacle(Collider collider);
private:
	void PositionToRect ();

private:
	bool		 m_IsEnable;
	unsigned int m_Width;
	unsigned int m_Height;
	DXRECT	     m_Rc;
	float		 m_ScreenX;
	float		 m_ScreenY;
	float m_WorldX;
	float m_WorldY;
	COLLIDER_COLOR m_Color;
	COLLIDER_TYPE m_ColliderType;
	bool m_isFloor;

	float m_PointX1;
	float m_PointY1;
	float m_PointX2;
	float m_PointY2;

public:
	bool IsEnable () { return m_IsEnable; }
	DXRECT GetRect () { return m_Rc; }
	float GetLeft () { return m_Rc.left; }
	float GetTop () { return m_Rc.top; }
	float GetRight () { return m_Rc.right; }
	float GetBottom () { return m_Rc.bottom; }
	float GetCenterX () { return m_Rc.left + ( m_Rc.right - m_Rc.left ); }
	float GetCenterY () { return m_Rc.top + ( m_Rc.bottom - m_Rc.top ); }
	DWORD GetWidth () { return m_Width; }
	DWORD GetHeight () { return m_Height; }
	COLLIDER_COLOR GetColor () { return m_Color; }
	float GetPointX1 () { return m_PointX1; }
	float GetPointX2 () { return m_PointX2; }
	float GetPointY1 () { return m_PointY1; }
	float GetPointY2 () { return m_PointY2; }
	void SetColor_GREEN () { m_Color = COLOR_GREEN; }
public:
	static void Rectangle ( float left, float top, float right, float bottom );
};

