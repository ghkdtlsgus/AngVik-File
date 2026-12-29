#include "stdafx.h"
#include "MapEditor.h"
#include <windows.h>

MapEditor::MapEditor ()
{
	m_Width = 3000;
	m_Height = 3000;
}

MapEditor::~MapEditor ()
{
}

void MapEditor::Update ()
{
	POINT pt = DXApp::GetInst ()->GetMousePtToClient ();

	pt.x += CAMERA->GetWorldX ();
	pt.y += CAMERA->GetWorldY ();
}

void MapEditor::Render ()
{
	SPRITEMANAGER->FindSprite ( "Ãæµ¹¸Ê" )->Render ( -CAMERA->GetWorldX(), -CAMERA->GetWorldY() );
}

void MapEditor::LoadCollisionMap ( string path, int width, int height )
{
	HBITMAP hBitmap = (HBITMAP)LoadImage ( NULL, path.c_str(), IMAGE_BITMAP, 0, 0,
		LR_CREATEDIBSECTION | LR_DEFAULTSIZE | LR_LOADFROMFILE );

	BITMAP bitmap;

	HDC hdc = GetDC ( DXAPP->GetHwnd () );
	HDC bitmapDC = CreateCompatibleDC ( hdc );
	GetObject ( hBitmap, sizeof ( BITMAP ), &bitmap );

	SelectObject ( bitmapDC, hBitmap );

	for (int y = 0; y < height; ++y)
	{
		for (int x = 0; x < width; ++x)
		{
			COLORREF rgb = GetPixel ( bitmapDC, x, y );

			PIXEL_KIND pixelKind;

			if (rgb == RGB ( 255, 0, 0 ))
			{
				pixelKind = PIXEL_COLLISION;
			}
			else if (rgb == RGB ( 0, 0, 255 ))
			{
				pixelKind = PIXEL_TILE;
			}
			else
			{
				pixelKind = PIXEL_NONE;
			}

			m_vPixel.push_back ( pixelKind );
		}
	}

	ReleaseDC ( DXAPP->GetHwnd(), bitmapDC );
}

void MapEditor::WriteGameMap ()
{
	HANDLE		hFile;
	DWORD		dwByte;

	hFile = CreateFile ( "data/map.dat", GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );

	for (int i = 0; i < m_vPixel.size (); ++i)
	{
		WriteFile ( hFile, (void*)(&m_vPixel[i]), sizeof ( Pixel ), &dwByte, NULL );
	}

	CloseHandle ( hFile );
}

void MapEditor::LeadGameMap ()
{
	HANDLE		hFile;
	DWORD		dwByte;

	hFile = CreateFile ( "data/map.dat", GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );

	for (int i = 0; i < m_vPixel.size (); ++i)
	{
		ReadFile ( hFile, (void*)( &m_vPixel[i] ), sizeof ( Pixel ), &dwByte, NULL );
	}

	CloseHandle ( hFile );
}
