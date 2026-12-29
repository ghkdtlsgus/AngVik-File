
#include "stdafx.h"
#include "Camera.h"
#include "DXApp.h"

bool Camera::m_isRenderingCollider = true;

Camera::Camera ()	:
	m_FadeAlpha(0),
	m_MoveMode(MOVE_MODE_GENERAL)
{
	m_LinkObject = NULL;
	m_isTransmission = false;
	m_DistanceRate = 0;


}


Camera::~Camera ()
{
}

void Camera::Init ( float x, float y, float z, float screenTargetX, float screenTargetY )
{
	m_X = x;
	m_Y = y;
	m_Z = z;
	m_ScreenTargetX = screenTargetX;
	m_ScreenTargetY = screenTargetY;
	m_Speed = 5.f;
	m_MoveRate = 0;

}

void Camera::Update ()
{
	// 카메라와 오브젝트가 연결되어 있다면
	if (!m_isTransmission)
	{
		if (m_LinkObject)
		{
			if (m_MoveMode == MOVE_MODE_GENERAL)
			{
				//카메라의 위치는 곧 오브젝트의 세계 좌표가 된다
				m_X = m_LinkObject->GetWorldX () - m_ScreenTargetX;
				m_Y = m_LinkObject->GetWorldY () - m_ScreenTargetY;
			}
			else if (m_MoveMode == MOVE_MODE_FLEXIBLE)
			{
				// 한 프레임 사이에 이동한 경우
				if (m_DistanceRate == 0 && m_LinkObject->GetWorldX () - m_ScreenTargetX != m_SourX)
				{
					// 카메라 이동
					m_DestX = m_LinkObject->GetWorldX () - m_ScreenTargetX;
					m_DistanceRate = m_DestX - m_SourX;
				}

				// 카메라가 이동해야하는 경우
				if(m_DistanceRate != 0)
				{
					m_X = m_SourX + ( m_DestX - m_SourX ) * m_MoveRate;
					
					m_MoveRate += 0.02f;

					if (m_MoveRate > 1.f)
					{
						// 카메라가 이동을 다한 경우 초기화
						m_DistanceRate = 0;
						m_MoveRate = 0;
					}
				}



				// 이전 위치와 이동할 위치를 계산
				m_SourX = m_LinkObject->GetWorldX () - m_ScreenTargetX;
			}
		}
	}
	// 카메라 직접 이동
	else
	{
		if (KEYMANAGER->isStayKeyDown ( VK_NUMPAD4 ))
		{
			m_X -= m_Speed;
		}
		if (KEYMANAGER->isStayKeyDown ( VK_NUMPAD6 ))
		{
			m_X += m_Speed;
		}
		if (KEYMANAGER->isStayKeyDown ( VK_NUMPAD8 ))
		{
			m_Y -= m_Speed;
		}
		if (KEYMANAGER->isStayKeyDown ( VK_NUMPAD2 ))
		{
			m_Y += m_Speed;
		}
		if (KEYMANAGER->isStayKeyDown ( VK_F4 ))
		{
			if (m_Z <= CAMERA_MIN_Z)
				m_Z = CAMERA_MIN_Z;
			else
				m_Z -= m_Speed;
		}
		if (KEYMANAGER->isStayKeyDown ( VK_F5 ))
		{
			if (m_Z >= CAMERA_MAX_Z)
				m_Z = CAMERA_MAX_Z;
			else
				m_Z += m_Speed;
		}
	}

	// 카메라가 화면을 넘어가지 않게 방지함
	if (m_X < 0)
		m_X = 0;

	if (m_X > m_WorldWidth - WIN_WIDTH)
		m_X = m_WorldWidth - WIN_WIDTH;

	if (m_Y < 0)
		m_Y = 0;
	if (m_Y > m_WorldHeight - WIN_HEIGHT)
		m_Y = m_WorldHeight - WIN_HEIGHT;

	// 카메라가 찍는 세계의 지점을 구함
	m_WorldTargetX = m_X + m_ScreenTargetX;
	m_WorldTargetY = m_Y + m_ScreenTargetY;
}

void Camera::SetWorld ( float width, float height )
{
	m_WorldWidth = width;
	m_WorldHeight = height;
}

void Camera::OutputWorldCoordinateOfPt (float x, float y)
{
	POINT pt = DXApp::GetInst ()->GetMousePtToClient ();

	pt.x += CAMERA->GetWorldX ();
	pt.y += CAMERA->GetWorldY ();

	char strBuf[256];
	wsprintf ( strBuf, "Mouse World Pt : %d, %d", pt.x, pt.y );
	DXApp::GetInst ()->DrawDXText ( x, y, strBuf );
}

void Camera::WorldToScreen ( Object* object )
{
	object->SetScreenX ( object->GetWorldX () - m_WorldTargetX + m_ScreenTargetX );
	object->SetScreenY ( object->GetWorldY () - m_WorldTargetY + m_ScreenTargetY );
}

void Camera::WorldToScreen ( float * screenX, float * screenY, float worldX, float worldY )
{
	*screenX = ( worldX - m_WorldTargetX + m_ScreenTargetX );
	*screenY = ( worldY - m_WorldTargetY + m_ScreenTargetY );
}

void Camera::LinkObject ( Object * object )
{
	m_LinkObject = object;

	if (m_LinkObject)
	{
		m_DestX = m_LinkObject->GetWorldX () - m_ScreenTargetX;
		m_DestY = m_LinkObject->GetWorldY () - m_ScreenTargetY;
	}
}

void Camera::RenderFade ()
{
	SPRITEMANAGER->FindSprite ( "페이드" )->Alpha ( m_FadeAlpha );
	SPRITEMANAGER->FindSprite ( "페이드" )->SetSize ( WIN_WIDTH, WIN_HEIGHT );
	SPRITEMANAGER->FindSprite ( "페이드" )->Render ( 0, 0 );
}

void Camera::FadeIn ( float speed )
{
	m_FadeAlpha -= speed;

	if (m_FadeAlpha < 0)
		m_FadeAlpha = 0.f;
}

void Camera::FadeOut ( float speed )
{
	m_FadeAlpha += speed;

	if (m_FadeAlpha > 1)
		m_FadeAlpha = 1.f;
}