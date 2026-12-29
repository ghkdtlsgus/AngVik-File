#include "stdafx.h"

#include "MainGame.h"
#include "DXApp.h"
#include "Bird.h"

void MainGame::Init ()
{
	srand ( (unsigned)time ( NULL ) );
	INVENTORY->Init ();

	// 플레이어 //
	PLAYER->Init ();
	ITEMMANAGER->GetItemList()->clear();

	// 카메라 //
	CAMERA->Init ( 0, 0, 100, WIN_WIDTH / 2, WIN_HEIGHT / 2 );
	CAMERA->SetWorld ( TERRAIN->GetWidth (), TERRAIN->GetHeight () );
	CAMERA->LinkObject ( PLAYER );
	CAMERA->SetFadeAlpha ( 1.f );

	// 스테이지 //
	STAGE->Init ( CAMERA, PLAYER, TERRAIN, *MONSTERMANAGER->GetMonsterList (),
		EFFECTMANAGER->GetEffectList (), ITEMMANAGER->GetItemList () );
	//STAGEMANAGER->MakeStage ( "스테이지1", *STAGE );

	Bird::GetInst ()->Init ();
}

void MainGame::Update ()
{
	if (KEYMANAGER->isOnceKeyDown ( 'Q' ))
		ITEMMANAGER->MakeItem (rand() % 4, rand () % 4, rand () % 4 * 100 + PLAYER->GetWorldX(), PLAYER->GetWorldY () - 100 );//rand() % 4, rand() % 4, rand() % 4 * 100, 100);
	STAGE->Update ();
	DEVELOPERMODE->Update ();

}

void MainGame::Render ()
{
	STAGE->Render ();
	DEVELOPERMODE->Render ();
}
