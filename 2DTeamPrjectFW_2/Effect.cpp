#include "stdafx.h"
#include "Effect.h"


Effect::Effect ()
{
	m_Degree = 0;
}


Effect::~Effect ()
{

}


void Effect::Init ( string spriteKey, EFFECT_KIND effectKind )
{
	m_Sprite = SPRITEMANAGER->InsertSpriteData(spriteKey);
	m_Width = m_Sprite.GetWidth ();
	m_Height = m_Sprite.GetHeight ();
	m_effectKind = effectKind;
	m_Name = spriteKey;
}

void Effect::Init ( string spriteKey, EFFECT_KIND effectKind, Collider collider )
{
	m_Sprite	 = SPRITEMANAGER->InsertSpriteData ( spriteKey );
	m_Width = m_Sprite.GetWidth ();
	m_Height = m_Sprite.GetHeight ();
	m_Collider   = collider;
	m_effectKind = effectKind;
	m_Collider.Init ( 0, 0, m_Width, m_Height );
	m_Collider.Enable ();
	m_Name = spriteKey;
}

void Effect::Update ()
{
	if (m_Collider.IsEnable ())
		m_Collider.Update (m_WorldX, m_WorldY);
	if (m_Name == "ÆÄÆ¼Å¬")
	{
		m_Degree+=20;
		m_Sprite.Rotate(m_Degree);
	}
	if (m_Sprite.IsOncePlay ())
	{
		m_Degree = 0;
		Destroy ();
	}
}

void Effect::Render ()
{
	CAMERA->WorldToScreen ( this );
	m_Sprite.Render ( m_ScreenX, m_ScreenY);

	if (m_Collider.IsEnable ())
		m_Collider.Render ();
}
