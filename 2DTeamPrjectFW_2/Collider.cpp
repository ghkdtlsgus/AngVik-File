#include "stdafx.h"

#include "Collider.h"

#include "SpriteManager.h"
#include "DXSprite.h"

#include <windows.h>
#include "DXApp.h"

bool Collider::m_isRendering = false;

Collider::Collider ()	: 
	m_WorldX(0),
	m_WorldY(0),
	m_Width(0),
	m_Height(0),
	m_IsEnable(false)
{
}


Collider::~Collider ()
{
	//delete m_pSprite;
	//m_pSprite = NULL;
}

void Collider::Init ( float x, float y, int width, int height, COLLIDER_COLOR color )
{
	m_ColliderType = TYPE_RECT;
	m_IsEnable = true;
	m_Width = width;
	m_Height = height;
	m_Rc.left = m_WorldX = x;
	m_Rc.top = m_WorldY = y;
	m_Rc.right = m_Rc.left + width;
	m_Rc.bottom = m_Rc.top + height;

	m_Color = color;
}

void Collider::InitLine ( float px1, float py1, float px2, float py2 )
{
	m_ColliderType = TYPE_LINE;
	m_IsEnable = true;

	m_PointX1 = px1;
	m_PointX2 = px2;

	m_PointY1 = py1;
	m_PointY2 = py2;

	m_Width = abs(m_PointX2 - m_PointX1);
	m_Height = abs(m_PointY2 - m_PointY1);

	m_WorldX = px1 > px2 ? m_PointX1 - m_Width : m_PointX1;
	m_WorldY = py1 > py2 ? m_PointY1 - m_Height : m_PointY1;

	m_Color = Collider::COLOR_BLUE;
}

void Collider::InitPixel ( float x, float y, COLLIDER_COLOR color )
{
	m_IsEnable = true;
	m_Width = 1;
	m_Height = 1;
	m_WorldX = x;
	m_WorldY = y;
	m_Rc.left = x;
	m_Rc.top = y;
	m_Rc.right = x;
	m_Rc.bottom = y;

	m_Color = color;
}

void Collider::InitRectType ( float left, float top, int right, int bottom, COLLIDER_COLOR color )
{
	m_ColliderType = TYPE_RECT;
	m_IsEnable = true;
	m_Width = right - left;
	m_Height = bottom - top;
	m_Rc.left = left;
	m_Rc.top = top;
	m_Rc.right = right;
	m_Rc.bottom = bottom;

	m_WorldX = left;
	m_WorldY = top;

	m_Color = color;
}

void Collider::Enable ()
{
	m_IsEnable = TRUE;
}

void Collider::Disable ()
{
	m_IsEnable = FALSE;
}

BOOL Collider::PtInRect ()
{
	POINT pt;

	RECT rc;
	rc.bottom = (LONG)m_Rc.bottom;
	rc.left = (LONG)m_Rc.left;
	rc.right = (LONG)m_Rc.right;
	rc.top = (LONG)m_Rc.top;
	GetCursorPos ( &pt );
	ScreenToClient ( DXApp::GetInst ()->GetHwnd (), &pt );

	return ::PtInRect ( &rc, pt );
}

bool Collider::LineInRect (Collider collider)
{
	//float x = collider.GetLeft ();
	//float y = collider.GetTop ();
	float colWidth = collider.GetWidth ();
	float colHeight = collider.GetHeight ();
	// (m_PointY2 - y) // 끝점과 오브젝트 사이의 y 거리
	// 
	// 선의 기준으로 좌표값을 구함

	float beginX = m_PointX2 > m_PointX1 ? m_PointX1 : m_PointX2;
	float beginY = m_PointY2 > m_PointY1 ? m_PointY1 : m_PointY2;
	float endX = m_PointX2 > m_PointX1 ? m_PointX2 : m_PointX1;
	float endY = m_PointY2 > m_PointY1 ? m_PointY2 : m_PointY1;

	float localX; 
	float localY;

	

	if (collider.GetBottom () < m_PointY2)
	{
		localX = collider.GetLeft () - beginX;
	}
	else
	{
		localX = endX - collider.GetLeft ();
	}

	localY = collider.GetBottom () - beginY;
	
	float width = abs( m_PointX2  - m_PointX1);
	float height = abs(m_PointY2 - m_PointY1);

	// x 위치에 따른 충돌 y 값
	float limitY = ( localX / width ) * height;

	bool isColl = ( collider.GetRight() > m_PointX1 && collider.GetLeft () <= m_PointX2 ) &&
		localY > limitY && collider.GetBottom () < endY + MAX_GRAVITY_ACCEL;

	if (isColl)
	{
		int a = 10;
	}

	return isColl;
}

void Collider::Update ()
{
	if (!m_IsEnable) return;

	PositionToRect ();
}

void Collider::Update ( float x, float y )
{
	if (!m_IsEnable) return;

	m_WorldX = x;
	m_WorldY = y;

	PositionToRect ();
}

void Collider::Render ()
{
	if (!m_isRendering) return;

	CAMERA->WorldToScreen ( &m_ScreenX, &m_ScreenY, m_WorldX, m_WorldY );

	if (!m_IsEnable) return;

	string str;
	switch (m_Color)
	{
	case COLOR_RED:
		str = "컬라이더빨강";
		break;
	case COLOR_BLUE:
		str = "컬라이더파랑";
		break;
	case COLOR_GREEN:
		str = "컬라이더초록";
		break;
	}

	SPRITEMANAGER->FindSprite ( str )->SetFixSize ( m_Width, m_Height );
	SPRITEMANAGER->FindSprite ( str )->Render ( m_ScreenX, m_ScreenY );
}

bool Collider::RectInRect ( Collider collider )
{
	DXRECT otherRc = collider.GetRect ();

	if (!m_IsEnable) return false;

	return m_Rc.left < otherRc.right && m_Rc.right > otherRc.left &&
		m_Rc.top < otherRc.bottom && m_Rc.bottom > otherRc.top;
}

bool Collider::RectInRectSide ( Collider collider )
{
	DXRECT rc = collider.GetRect ();
	// ->
	bool isCollisionLeft = 
		m_Rc.right > rc.left &&
		m_Rc.left < rc.left &&
		m_Rc.bottom > rc.top &&
		m_Rc.bottom <= rc.bottom;

	bool isCollisionRight = 
		m_Rc.left < rc.right &&
		m_Rc.right > rc.left &&
		m_Rc.bottom > rc.top &&
		m_Rc.bottom <= rc.bottom;


	return ( isCollisionLeft || isCollisionRight );
}

bool Collider::RectOnRect ( Collider collider )
{
	DXRECT rc = collider.GetRect ();

	bool isCollisionTop = m_Rc.top > rc.top - m_Height &&
		m_Rc.bottom < rc.top + 10 &&
		m_Rc.right > rc.left &&
		m_Rc.left < rc.right;

	return isCollisionTop;
}
bool Collider::RectOnRectObstacle(Collider collider)
{
	DXRECT rc = collider.GetRect();

	bool isCollisionTop = m_Rc.top > rc.top - m_Height-5 &&
		m_Rc.bottom < rc.top + 15 &&
		m_Rc.right > rc.left &&
		m_Rc.left < rc.right;

	return isCollisionTop;
}

bool Collider::PixelOnRect ( Collider pixel )
{
	DXRECT rc = pixel.GetRect ();

	bool isCollisionTop = m_Rc.top > rc.top - m_Height &&
		m_Rc.bottom < rc.top + 10 &&
		m_Rc.right > rc.left &&
		m_Rc.left < rc.right;

	return isCollisionTop;
}

void Collider::HandingRectSide ( Object * object )
{
	// 오브젝트 컬라이더
	Collider objectCollider = object->GetCollider ();

	// <- 충돌
	if (m_Rc.left < objectCollider.GetRight() + object->GetMoveX() && 
		m_Rc.right < objectCollider.GetRight() + object->GetMoveX ())
	{
		object->SetMoveX ( 0 );
	}

	// -> 충돌
	else if (m_Rc.right > objectCollider.GetRight () + object->GetMoveX () &&
		m_Rc.left > objectCollider.GetLeft () + object->GetMoveX ())
	{
		object->SetMoveX ( 0 );
	}
}

void Collider::HandingRectTop ( Object * object )
{
	// Y값 이동 초기화
	object->SetMoveY ( 0 );

	// 중력 가속도 초기화
	object->SetGravityAccel ( 0 );
}


bool Collider::RectLandingRect(Collider * collider, float Width, float Height,float GravityPlus)
{
	if (!m_IsEnable)	return false;
	if (m_Rc.left>collider->GetLeft() - Width / 2 && m_Rc.right<collider->GetRight() + Width / 2)
	{
		return collider->GetTop() - Height > m_Rc.top&&collider->GetTop() - Height - GravityPlus <= m_Rc.top;
	}
	return false;

}

bool Collider::RectOntheRect(Collider * collider, float Width)
{
	if (!m_IsEnable)	return false;
	if (m_Rc.left>collider->GetLeft() - Width / 2 && m_Rc.right<collider->GetRight() + Width / 2)
	{
		return m_Rc.bottom <= collider->GetTop();
	}
	return false;
}

void Collider::PositionToRect ()
{
	m_Rc.left = m_WorldX;
	m_Rc.right = m_WorldX + m_Width;
	m_Rc.top = m_WorldY;
	m_Rc.bottom = m_WorldY + m_Height;
}

//void Collider::Rectangle ( float left, float top, float right, float bottom )
//{
//	SPRITEMANAGER->FindSprite ( "컬라이더" )->SetFixSize ( right - left, bottom - top );
//	SPRITEMANAGER->FindSprite ( "컬라이더" )->Render ( left, top );
//}

