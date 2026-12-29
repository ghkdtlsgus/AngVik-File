#include "stdafx.h"
#include "DeveloperMode.h"
#include "MapEditor.h"
#include "DXApp.h"


DeveloperMode::DeveloperMode ()	:
	m_isMapEditorMode(false)
{
}


DeveloperMode::~DeveloperMode ()
{
}

void DeveloperMode::Update ()
{
	if (KEYMANAGER->isOnceKeyDown ( VK_F1 ))
	{
		Collider::m_isRendering = !Collider::m_isRendering;
		
	}
	if (KEYMANAGER->isOnceKeyDown ( VK_F2 ))
	{
		CAMERA->SwitchTransmission ();
	}
	if (KEYMANAGER->isOnceKeyDown ( VK_F3 ))
	{
		CAMERA->UpSpeed ();
	}
	if (KEYMANAGER->isOnceKeyDown ( VK_F4 ))
	{
		CAMERA->DownSpeed ();
	}
	if (KEYMANAGER->isOnceKeyDown ( VK_F5 ))
	{
		PLAYER->SetWorldX ( CAMERA->GetWorldX( ) + WIN_WIDTH / 2 );
		PLAYER->SetWorldY ( CAMERA->GetWorldY( ) );
	}

	if (m_isMapEditorMode)
		MapEditor::GetInst ()->Update ();
}

void DeveloperMode::Render ()
{
	if (m_isMapEditorMode)
		MapEditor::GetInst ()->Render ();

	float x = 500;
	float y = 400;
	//DXApp::GetInst ()->DrawDXText ( x + 10, y + 10, "[Developer Mode]" );
	//DXApp::GetInst ()->DrawDXText ( x + 10, y + 30, "F1 Key - Switch Rendering Collider" );
	//DXApp::GetInst ()->DrawDXText ( x + 10, y + 50, "F2 Key - Transmission Control Camera" );
	//DXApp::GetInst ()->DrawDXText ( x + 10, y + 70, "F3/F4 Key - Camera Speed Up / Down" );
	//DXApp::GetInst ()->DrawDXText ( x + 10, y + 90, "F5 Key - Player Move" );

	//CAMERA->OutputWorldCoordinateOfPt ( 100, 500 );


}
