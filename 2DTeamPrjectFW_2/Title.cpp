#include "stdafx.h"
#include "Title.h"


Title::Title ()
{
}


Title::~Title ()
{
}

void Title::Init ()
{
	SOUNDMANAGER->stop ( "Stage BGM" );
	SOUNDMANAGER->stop ( "엔딩" );
	CAMERA->SetFadeAlpha ( 1.f );
	SOUNDMANAGER->play ( "타이틀배경", 0.5f );

	vtitle.clear ();
	vtitle_All.clear ();
	vText.clear ();

	// title_num_0
	SetXY.X = 600;
	SetXY.Y = 150;
	vtitle.push_back ( SetXY );
	SetXY.X = -470;
	SetXY.Y = 150;
	vtitle.push_back ( SetXY );
	vtitle_All.push_back ( vtitle );
	vtitle.clear ();
	for (int i = 0; i != 6; i++)  // title_num_1 구름 벡터에 담기 
	{
		SetXY.X = -512 + ( i * 256 );
		SetXY.Y = 130;
		vtitle.push_back ( SetXY );
	}
	vtitle_All.push_back ( vtitle );
	vtitle.clear ();
	//title_num_2 벡터에 담기
	SetXY.X = 100;
	SetXY.Y = 120;
	vtitle.push_back ( SetXY );
	vtitle_All.push_back ( vtitle );
	vtitle.clear ();

	// title_num_4 벡터에 담기
	SetXY.X = 100;
	SetXY.Y = 125;
	vtitle.push_back ( SetXY );
	vtitle_All.push_back ( vtitle );
	vtitle.clear ();

	for (int i = 0; i != 3; i++)  // title_num_3 벡터에 담는다
	{
		SetXY.X = -468 + ( i * 256 ); //256
		SetXY.Y = 200;
		vtitle.push_back ( SetXY );
	}
	vtitle_All.push_back ( vtitle );
	vtitle.clear ();


	for (int i = 0; i != 3; i++)  // title_num_5 벡터에 담는다
	{
		SetXY.X = 256 + ( i * 256 );
		SetXY.Y = 200;
		vtitle.push_back ( SetXY );
	}
	vtitle_All.push_back ( vtitle );
	vtitle.clear ();

	// title_num_6 벡터에 담기
	SetXY.X = -25;
	SetXY.Y = 170;
	vtitle.push_back ( SetXY );
	vtitle_All.push_back ( vtitle );
	vtitle.clear ();

	for (int i = 0; i != 6; i++)  // title_num_7 벡터에 담는다
	{
		SetXY.X = -462 + ( i * 256 );
		SetXY.Y = 180;
		vtitle.push_back ( SetXY );
	}
	vtitle_All.push_back ( vtitle );
	vtitle.clear ();

	//title_num_77
	SetXY.X = -350;
	SetXY.Y = 350;
	vtitle.push_back ( SetXY );
	vtitle_All.push_back ( vtitle );
	vtitle.clear ();

	// title_num_8 벡터에 담기
	SetXY.X = -470;
	SetXY.Y = -50;
	vtitle.push_back ( SetXY );
	vtitle_All.push_back ( vtitle );
	vtitle.clear ();

	// title_num_9 벡터에 담기
	SetXY.X = 530;
	SetXY.Y = -50;
	vtitle.push_back ( SetXY );
	vtitle_All.push_back ( vtitle );
	vtitle.clear ();

	// title_logo 벡터에 담기
	SetXY.X = 370;
	SetXY.Y = 170;
	vtitle.push_back ( SetXY );
	vtitle_All.push_back ( vtitle );
	vtitle.clear ();


	//title_head 선언 
	Title_head.X = -50;
	Title_head.Y = 370;

	//title_headhind 선언
	Title_headhind.X = -50;
	Title_headhind.Y = 401;

	//START
	for (int i = 0; i != 5; i++)
	{
		SetTEXT.X = 260 + ( i * 13 );
		SetTEXT.Y = 380;
		SetTEXT.SaveX = SetTEXT.X;
		SetTEXT.SaveY = SetTEXT.Y;
		if (i == 0) { SetTEXT.Setframe_X = 28; SetTEXT.Setframe_Y = 0; }
		else if (i == 1) { SetTEXT.Setframe_X = 19; SetTEXT.Setframe_Y = 1; }
		else if (i == 2) { SetTEXT.Setframe_X = 0; SetTEXT.Setframe_Y = 1; }
		else if (i == 3) { SetTEXT.Setframe_X = 17; SetTEXT.Setframe_Y = 1; }
		else { SetTEXT.Setframe_X = 19; SetTEXT.Setframe_Y = 1; }
		vText.push_back ( SetTEXT );
	}

	for (int i = 0; i != 7; i++)
	{
		SetTEXT.X = 470 + ( i * 13 );
		SetTEXT.Y = 380;
		SetTEXT.SaveX = SetTEXT.X;
		SetTEXT.SaveY = SetTEXT.Y;
		if (i == 0) { SetTEXT.Setframe_X = 24; SetTEXT.Setframe_Y = 0; }
		else if (i == 1) { SetTEXT.Setframe_X = 15; SetTEXT.Setframe_Y = 1; }
		else if (i == 2) { SetTEXT.Setframe_X = 19; SetTEXT.Setframe_Y = 1; }
		else if (i == 3) { SetTEXT.Setframe_X = 8; SetTEXT.Setframe_Y = 1; }
		else if (i == 4) { SetTEXT.Setframe_X = 14; SetTEXT.Setframe_Y = 1; }
		else if (i == 5) { SetTEXT.Setframe_X = 13; SetTEXT.Setframe_Y = 1; }
		else { SetTEXT.Setframe_X = 18; SetTEXT.Setframe_Y = 1; }
		vText.push_back ( SetTEXT );
	}
	for (int i = 0; i != 4; i++)
	{
		SetTEXT.X = 700 + ( i * 13 );
		SetTEXT.Y = 380;
		SetTEXT.SaveX = SetTEXT.X;
		SetTEXT.SaveY = SetTEXT.Y;
		if (i == 0) { SetTEXT.Setframe_X = 14; SetTEXT.Setframe_Y = 0; }
		else if (i == 1) { SetTEXT.Setframe_X = 23; SetTEXT.Setframe_Y = 1; }
		else if (i == 2) { SetTEXT.Setframe_X = 8; SetTEXT.Setframe_Y = 1; }
		else { SetTEXT.Setframe_X = 19; SetTEXT.Setframe_Y = 1; }
		vText.push_back ( SetTEXT );
	}
	Start = true;
	Options = false;
	Exit = false;
	Startonestart = true;
	Optionsonestart = false;
	Exitonestart = false;
	StartClick = false;
	NowStart = false;
	BackClick = false;
	NowMenu = true;
	StartAlpha = 0.0f;
	MapSpeed = 1.0f;
	Texttimer = 10;
	Alpha = 0.0f;
	Is_StartAlphaPlus = false;
	Is_AlphaPlus = true;
	SetXY.X = -100;
	SetXY.Y = 40;
	vStarttitle.push_back ( SetXY );

	SetXY.X = -100;
	SetXY.Y = 385;
	vStarttitle.push_back ( SetXY );

	SetXY.X = -100;
	SetXY.Y = 430;
	vStarttitle.push_back ( SetXY );

	int SetX = 350;
	int SetY = 43;
	Pushback_Text ( SetX + ( 0 * 13 ), SetY, 34, 0 );//Y
	Pushback_Text ( SetX + ( 1 * 13 ), SetY, 14, 1 );//o
	Pushback_Text ( SetX + ( 2 * 13 ), SetY, 20, 1 );//u
	Pushback_Text ( SetX + ( 3 * 13 ), SetY, 17, 1 );//r
	SetX = 413;
	Pushback_Text ( SetX + ( 0 * 13 ), SetY, 5, 1 ); //f
	Pushback_Text ( SetX + ( 1 * 13 ), SetY, 0, 1 );//a
	Pushback_Text ( SetX + ( 2 * 13 ), SetY, 19, 1 ); //t
	Pushback_Text ( SetX + ( 3 * 13 ), SetY, 7, 1 );//h
	Pushback_Text ( SetX + ( 4 * 13 ), SetY, 4, 1 );//e
	Pushback_Text ( SetX + ( 5 * 13 ), SetY, 17, 1 ); // r
	SetX = 505;
	Pushback_Text ( SetX + ( 0 * 13 ), SetY, 22, 1 ); //w
	Pushback_Text ( SetX + ( 1 * 13 ), SetY, 0, 1 );//a
	Pushback_Text ( SetX + ( 2 * 13 ), SetY, 18, 1 );//s

	SetX = 558;
	Pushback_Text ( SetX + ( 0 * 13 ), SetY, 0, 1 ); //a
	Pushback_Text ( SetX + ( 1 * 13 ), SetY, 27, 1 ); //.
	Pushback_Text ( SetX + ( 2 * 13 ), SetY, 27, 1 ); //.
	Pushback_Text ( SetX + ( 3 * 13 ), SetY, 27, 1 ); //.



													  //King
	SetX = 150;
	SetY = 395;
	Pushback_Text ( SetX + ( 0 * 13 ), SetY, 20, 0 );
	Pushback_Text ( SetX + ( 1 * 13 ), SetY, 8, 1 );
	Pushback_Text ( SetX + ( 2 * 13 ), SetY, 13, 1 );
	Pushback_Text ( SetX + ( 3 * 13 ), SetY, 6, 1 );

	SetX = 330;
	Pushback_Text ( SetX + ( 0 * 13 ), SetY, 21, 0 );
	Pushback_Text ( SetX + ( 1 * 13 ), SetY, 0, 1 );
	Pushback_Text ( SetX + ( 2 * 13 ), SetY, 13, 1 ); //n
	Pushback_Text ( SetX + ( 3 * 13 ), SetY, 2, 1 );
	Pushback_Text ( SetX + ( 4 * 13 ), SetY, 4, 1 );
	Pushback_Text ( SetX + ( 5 * 13 ), SetY, 17, 1 );

	SetX = 498;
	Pushback_Text ( SetX + ( 0 * 13 ), SetY, 28, 0 );
	Pushback_Text ( SetX + ( 1 * 13 ), SetY, 7, 1 );
	Pushback_Text ( SetX + ( 2 * 13 ), SetY, 4, 1 ); //e
	Pushback_Text ( SetX + ( 3 * 13 ), SetY, 15, 1 );
	Pushback_Text ( SetX + ( 4 * 13 ), SetY, 7, 1 );
	Pushback_Text ( SetX + ( 5 * 13 ), SetY, 4, 1 );
	Pushback_Text ( SetX + ( 6 * 13 ), SetY, 17, 1 );
	Pushback_Text ( SetX + ( 7 * 13 ), SetY, 3, 1 );

	SetX = 680;
	Pushback_Text ( SetX + ( 0 * 13 ), SetY, 25, 0 );
	Pushback_Text ( SetX + ( 1 * 13 ), SetY, 0, 1 );
	Pushback_Text ( SetX + ( 2 * 13 ), SetY, 11, 1 ); //e
	Pushback_Text ( SetX + ( 3 * 13 ), SetY, 0, 1 );
	Pushback_Text ( SetX + ( 4 * 13 ), SetY, 3, 1 );
	Pushback_Text ( SetX + ( 5 * 13 ), SetY, 8, 1 );
	Pushback_Text ( SetX + ( 6 * 13 ), SetY, 13, 1 );

	SetX = 130;
	SetY = 440;
	Pushback_Text ( SetX + ( 0 * 13 ), SetY, 11, 0 );
	Pushback_Text ( SetX + ( 1 * 13 ), SetY, 14, 1 );
	Pushback_Text ( SetX + ( 2 * 13 ), SetY, 19, 1 );
	Pushback_Text ( SetX + ( 3 * 13 ), SetY, 19, 1 );
	Pushback_Text ( SetX + ( 4 * 13 ), SetY, 11, 1 );
	Pushback_Text ( SetX + ( 5 * 13 ), SetY, 4, 1 );
	Pushback_Text ( SetX + ( 6 * 13 ), SetY, 17, 1 );

	SetX = 325;
	Pushback_Text ( SetX + ( 0 * 13 ), SetY, 25, 0 );
	Pushback_Text ( SetX + ( 1 * 13 ), SetY, 4, 1 );
	Pushback_Text ( SetX + ( 2 * 13 ), SetY, 0, 1 );
	Pushback_Text ( SetX + ( 3 * 13 ), SetY, 18, 1 );
	Pushback_Text ( SetX + ( 4 * 13 ), SetY, 0, 1 );
	Pushback_Text ( SetX + ( 5 * 13 ), SetY, 13, 1 );
	Pushback_Text ( SetX + ( 6 * 13 ), SetY, 19, 1 );

	SetX = 510;
	Pushback_Text ( SetX + ( 0 * 13 ), SetY, 27, 0 );
	Pushback_Text ( SetX + ( 1 * 13 ), SetY, 0, 1 );
	Pushback_Text ( SetX + ( 2 * 13 ), SetY, 13, 1 );
	Pushback_Text ( SetX + ( 3 * 13 ), SetY, 3, 1 );
	Pushback_Text ( SetX + ( 4 * 13 ), SetY, 14, 1 );
	Pushback_Text ( SetX + ( 5 * 13 ), SetY, 12, 1 );

	SetX = 700;
	Pushback_Text ( SetX + ( 0 * 13 ), SetY, 11, 0 );
	Pushback_Text ( SetX + ( 1 * 13 ), SetY, 0, 1 );
	Pushback_Text ( SetX + ( 2 * 13 ), SetY, 2, 1 );
	Pushback_Text ( SetX + ( 3 * 13 ), SetY, 10, 1 );


	Character_X = 450;
	Character_Y = 150;
	King = false;
	Lancer = false;
	Shepherd = false;
	Paladin = false;
	Bottler = false;
	Peasant = false;
	Back = false;
}

void Title::Update ()
{
	CAMERA->FadeIn ( 0.03f );
	//키 입력받기
	Keyinput ();

	//구름 흔들기
	Cloudmove ();

	//문자 흔들기 
	Textmove ();

	if (Texttimer == -21) Texttimer = 20;

	Movearrow ();
	headarrowmove ();

	//키보드이동시 arrow xy좌표잡기
	arrowset ();
	_StartClick ();
	_BackClick ();

	//Alpha값
	if (Is_AlphaPlus)
	{
		( Alpha < 1.0f ) ? Alpha += 0.02f : NULL;
	}
	else
	{
		( Alpha > 0.0f ) ? Alpha -= 0.02f : NULL;
	}
	if (Is_StartAlphaPlus)
	{
		( StartAlpha < 1.0f ) ? StartAlpha += 0.02f : NULL;
	}
	else
	{
		( StartAlpha > 0.0f ) ? StartAlpha -= 0.02f : NULL;
	}
}

void Title::Render ()

{
	CAMERA->WorldToScreen ( this );
	SPRITEMANAGER->FindSprite ( "titlebg" )->SetFixSize ( 960, 330 );
	SPRITEMANAGER->FindSprite ( "titlebg" )->Render ( 0, 0 );
	for (int i = 0; i < vtitle_All.size (); i++)
	{
		for (int j = 0; j < vtitle_All[i].size (); j++)
		{
			if (i == 0)
			{
				SPRITEMANAGER->FindSprite ( "title_num_0" )->SetSize ( 1.0, 1.1 );
				SPRITEMANAGER->FindSprite ( "title_num_0" )->Render ( vtitle_All[i][j].X, vtitle_All[i][j].Y );
			}
			else if (i == 1)
			{
				SPRITEMANAGER->FindSprite ( "title_num_1" )->Render ( vtitle_All[i][j].X, vtitle_All[i][j].Y );
			}
			else if (i == 2)
			{
				SPRITEMANAGER->FindSprite ( "title_num_2" )->Render ( vtitle_All[i][j].X, vtitle_All[i][j].Y );
			}
			else if (i == 3)
			{
				SPRITEMANAGER->FindSprite ( "title_num_4" )->Render ( vtitle_All[i][j].X, vtitle_All[i][j].Y );
			}
			else if (i == 4)
			{

				SPRITEMANAGER->FindSprite ( "title_num_3" )->Render ( vtitle_All[i][j].X, vtitle_All[i][j].Y );
			}
			else if (i == 5)
			{

				SPRITEMANAGER->FindSprite ( "title_num_5" )->Render ( vtitle_All[i][j].X, vtitle_All[i][j].Y );
			}
			else if (i == 6)
			{

				SPRITEMANAGER->FindSprite ( "title_num_6" )->Render ( vtitle_All[i][j].X, vtitle_All[i][j].Y );
			}
			else if (i == 7)
			{

				SPRITEMANAGER->FindSprite ( "title_num_7" )->Render ( vtitle_All[i][j].X, vtitle_All[i][j].Y );
			}
			else if (i == 8)
			{
				SPRITEMANAGER->FindSprite ( "sprite4-sheet0" )->Render ( vtitle_All[i][j].X, vtitle_All[i][j].Y );
			}
			else if (i == 9)
			{

				SPRITEMANAGER->FindSprite ( "title_num_8" )->Render ( vtitle_All[i][j].X, vtitle_All[i][j].Y );
			}
			else if (i == 10)
			{

				SPRITEMANAGER->FindSprite ( "title_num_9" )->Render ( vtitle_All[i][j].X, vtitle_All[i][j].Y );
			}
			else if (i == 11)
			{
				if (!NowStart)
				{
					SPRITEMANAGER->FindSprite ( "title_logo" )->Alpha ( Alpha );
					SPRITEMANAGER->FindSprite ( "title_logo" )->SetSize ( 0.9, 0.9 );
					SPRITEMANAGER->FindSprite ( "title_logo" )->Render ( vtitle_All[i][j].X, vtitle_All[i][j].Y );
				}

			}
		}
	}

	if (NowMenu)
	{
		SPRITEMANAGER->FindSprite ( "title_head" )->Alpha ( Alpha );
		SPRITEMANAGER->FindSprite ( "title_headhide" )->Alpha ( Alpha );
		SPRITEMANAGER->FindSprite ( "title_head" )->SetFixSize ( 1100, 39 );
		SPRITEMANAGER->FindSprite ( "title_head" )->Render ( Title_head.X, Title_head.Y );

		SPRITEMANAGER->FindSprite ( "title_headhide" )->SetFixSize ( 290, 8 );
		SPRITEMANAGER->FindSprite ( "title_headhide" )->Render ( Title_headhind.X, Title_headhind.Y );
	}
	if (NowStart)
	{
		for (Vititlexy iter = vStarttitle.begin (); iter != vStarttitle.end (); iter++)
		{
			SPRITEMANAGER->FindSprite ( "title_head" )->Alpha ( StartAlpha );
			SPRITEMANAGER->FindSprite ( "title_headhide" )->Alpha ( StartAlpha );
			SPRITEMANAGER->FindSprite ( "title_headhide" )->Alpha ( StartAlpha );
			if (iter == vStarttitle.begin ())
			{
				SPRITEMANAGER->FindSprite ( "title_headhide" )->SetFixSize ( 1300, 30 );
				SPRITEMANAGER->FindSprite ( "title_headhide" )->Render ( ( *iter ).X, ( *iter ).Y );
			}
			else if (iter == vStarttitle.begin () + 1)
			{
				SPRITEMANAGER->FindSprite ( "title_head" )->SetFixSize ( 1100, 35 );
				SPRITEMANAGER->FindSprite ( "title_head" )->Render ( ( *iter ).X, ( *iter ).Y );
			}
			else if (iter == vStarttitle.begin () + 2)
			{
				SPRITEMANAGER->FindSprite ( "title_head" )->SetFixSize ( 1100, 35 );
				SPRITEMANAGER->FindSprite ( "title_head" )->Render ( ( *iter ).X, ( *iter ).Y );
			}
		}
	}





	if (NowStart || NowMenu)
	{
		//LEFT arrow
		SPRITEMANAGER->FindSprite ( "title_arrow" )->SetFixSize ( Title_arrow_fixsizeX, 40 );
		SPRITEMANAGER->FindSprite ( "title_arrow" )->Render ( Title_arrow_left, Title_arrow.Y );

		//Right arrow
		SPRITEMANAGER->FindSprite ( "title_arrow" )->SetFixSize ( Title_arrow_fixsizeX_right, 40 );
		SPRITEMANAGER->FindSprite ( "title_arrow" )->Render ( Title_arrow_right, Title_arrow.Y );
	}


	// 파란색 화살표
	if (!NowStart) SPRITEMANAGER->FindSprite ( "title_arrow" )->Alpha ( Alpha );
	else SPRITEMANAGER->FindSprite ( "title_arrow" )->Alpha ( StartAlpha );
	SPRITEMANAGER->FindSprite ( "title_arrow" )->SetFixSize ( Title_arrow_body_fixsizeX, 40 );
	SPRITEMANAGER->FindSprite ( "title_arrow" )->Render ( Title_arrow.X, Title_arrow.Y );
	if (!NowStart)
	{
		for (viText = vText.begin (); viText != vText.end (); ++viText)
		{

			SPRITEMANAGER->FindSprite ( "text" )->SetSize ( 1.0, 1.0 );
			SPRITEMANAGER->FindSprite ( "text" )->SetFrameX ( ( *viText ).Setframe_X );
			SPRITEMANAGER->FindSprite ( "text" )->SetFrameY ( ( *viText ).Setframe_Y );
			SPRITEMANAGER->FindSprite ( "text" )->Stop ();
			SPRITEMANAGER->FindSprite ( "text" )->Alpha ( Alpha );
			SPRITEMANAGER->FindSprite ( "text" )->Render ( ( *viText ).X, ( *viText ).Y );

		}
	}
	if (NowStart)
	{

		//텍스트
		for (ViTEXT iter = vStartText.begin (); iter != vStartText.end (); ++iter)
		{
			if (iter < vStartText.begin () + 17)
			{
				SPRITEMANAGER->FindSprite ( "title_chat" )->SetFrameX ( ( *iter ).Setframe_X );
				SPRITEMANAGER->FindSprite ( "title_chat" )->SetFrameY ( ( *iter ).Setframe_Y );
				SPRITEMANAGER->FindSprite ( "title_chat" )->Stop ();
				SPRITEMANAGER->FindSprite ( "title_chat" )->Alpha ( StartAlpha );
				SPRITEMANAGER->FindSprite ( "title_chat" )->Render ( ( *iter ).X, ( *iter ).Y );
			}
			else
			{
				SPRITEMANAGER->FindSprite ( "text" )->SetFrameX ( ( *iter ).Setframe_X );
				SPRITEMANAGER->FindSprite ( "text" )->SetFrameY ( ( *iter ).Setframe_Y );
				SPRITEMANAGER->FindSprite ( "text" )->Stop ();
				SPRITEMANAGER->FindSprite ( "text" )->Alpha ( StartAlpha );
				SPRITEMANAGER->FindSprite ( "text" )->Render ( ( *iter ).X, ( *iter ).Y );
			}
		}
	}

	//캐릭터 렌더
	Renderchar ( King, 0 );
	Renderchar ( Lancer, 1 );
	Renderchar ( Shepherd, 2 );
	Renderchar ( Paladin, 3 );
	Renderchar ( Bottler, 4 );
	Renderchar ( Peasant, 5 );
	//랜덤
	if (Random)
	{
		SPRITEMANAGER->FindSprite ( "random" )->Render ( Character_X, Character_Y );
	}



}

void Title::arrowset ()
{
	if (Startonestart)
	{
		//몸통
		Title_arrow.X = 230;
		Title_arrow.Y = 370;
		Title_arrow_body_fixsizeX = 130;

		Title_arrow_fixsizeX = 15;
		Title_arrow_fixsizeX_right = 0;
		Title_arrow_left = -1000;
		Title_arrow_right = -1000;
		Startonestart = false;
	}
	if (Optionsonestart)
	{
		//몸통
		Title_arrow.X = 450; //30
		Title_arrow.Y = 370;
		Title_arrow_body_fixsizeX = 130;

		Title_arrow_fixsizeX = 15;
		Title_arrow_fixsizeX_right = 0;
		Title_arrow_left = -1000;
		Title_arrow_right = -1000;
		Optionsonestart = false;
	}
	if (Exitonestart)
	{
		//몸통
		Title_arrow.X = 660; //30
		Title_arrow.Y = 370;
		Title_arrow_body_fixsizeX = 130;

		Title_arrow_fixsizeX = 15;
		Title_arrow_fixsizeX_right = 0;
		Title_arrow_left = -1000;
		Title_arrow_right = -1000;
		Exitonestart = false;
	}
	if (Kingonestart)
	{
		Title_arrow.X = 95;
		Title_arrow.Y = 380;

		Title_arrow_fixsizeX = 15;
		Title_arrow_fixsizeX_right = 0;
		Title_arrow_left = -1000;
		Title_arrow_right = -1000;
		Kingonestart = false;
	}
	if (Lanceronestart)
	{
		Title_arrow.X = 285;
		Title_arrow.Y = 380;

		Title_arrow_fixsizeX = 15;
		Title_arrow_fixsizeX_right = 0;
		Title_arrow_left = -1000;
		Title_arrow_right = -1000;
		Lanceronestart = false;
	}
	if (Shepherdonestart)
	{
		Title_arrow.X = 465;
		Title_arrow.Y = 380;

		Title_arrow_fixsizeX = 15;
		Title_arrow_fixsizeX_right = 0;
		Title_arrow_left = -1000;
		Title_arrow_right = -1000;
		Shepherdonestart = false;
	}
	if (Paladinonestart)
	{
		Title_arrow.X = 640;
		Title_arrow.Y = 380;

		Title_arrow_fixsizeX = 15;
		Title_arrow_fixsizeX_right = 0;
		Title_arrow_left = -1000;
		Title_arrow_right = -1000;
		Paladinonestart = false;
	}
	if (Bottleronestart)
	{
		Title_arrow.X = 95;
		Title_arrow.Y = 425;

		Title_arrow_fixsizeX = 15;
		Title_arrow_fixsizeX_right = 0;
		Title_arrow_left = -1000;
		Title_arrow_right = -1000;
		Bottleronestart = false;
	}
	if (Peasantonestart)
	{
		Title_arrow.X = 285;
		Title_arrow.Y = 425;

		Title_arrow_fixsizeX = 15;
		Title_arrow_fixsizeX_right = 0;
		Title_arrow_left = -1000;
		Title_arrow_right = -1000;
		Peasantonestart = false;
	}
	if (Randomonestart)
	{
		Title_arrow.X = 465;
		Title_arrow.Y = 425;

		Title_arrow_fixsizeX = 15;
		Title_arrow_fixsizeX_right = 0;
		Title_arrow_left = -1000;
		Title_arrow_right = -1000;
		Randomonestart = false;
	}
	if (Backonestart)
	{
		Title_arrow.X = 640;
		Title_arrow.Y = 425;

		Title_arrow_fixsizeX = 15;
		Title_arrow_fixsizeX_right = 0;
		Title_arrow_left = -1000;
		Title_arrow_right = -1000;
		Backonestart = false;
	}
}

void Title::headarrowmove ()
{
	if (Start)
	{
		if (Title_arrow.X > 210)
		{
			Title_arrow.X--;
			Title_arrow_body_fixsizeX += 2;
		}

		if (Title_arrow_fixsizeX < 0)
		{
			Title_arrow_fixsizeX = 15;
			Title_arrow_fixsizeX_right = 15;
			Title_arrow_left = 205.f;
			Title_arrow_right = 370.0f;
		}
	}

	if (Options)
	{
		if (Title_arrow.X > 430)
		{
			Title_arrow.X--;
			Title_arrow_body_fixsizeX += 2;
		}

		if (Title_arrow_fixsizeX < 0)
		{
			if (Title_arrow.X == 430)
			{
				Title_arrow_fixsizeX = 15;
				Title_arrow_fixsizeX_right = 15;
				Title_arrow_left = 430.0f; //420 
				Title_arrow_right = 585.0f;
			}
		}
	}

	if (Exit)
	{
		if (Title_arrow.X > 640)
		{
			Title_arrow.X--;
			Title_arrow_body_fixsizeX += 2;
		}

		if (Title_arrow_fixsizeX < 0)
		{
			if (Title_arrow.X == 640)
			{
				Title_arrow_fixsizeX = 15;
				Title_arrow_fixsizeX_right = 15;
				Title_arrow_left = 640.0f; //420 
				Title_arrow_right = 795.0f;
			}
		}
	}
	if (King)
	{
		if (Title_arrow_fixsizeX < 0)
		{
			Title_arrow_fixsizeX = 15;
			Title_arrow_fixsizeX_right = 15;
			Title_arrow_left = 95.0f; //420 
			Title_arrow_right = 250.0f;
		}
	}
	if (Lancer)
	{
		if (Title_arrow_fixsizeX < 0)
		{
			Title_arrow_fixsizeX = 15;
			Title_arrow_fixsizeX_right = 15;
			Title_arrow_left = 285.0f; //420 
			Title_arrow_right = 440.0f;
		}
	}
	if (Shepherd)
	{
		if (Title_arrow_fixsizeX < 0)
		{
			Title_arrow_fixsizeX = 15;
			Title_arrow_fixsizeX_right = 15;
			Title_arrow_left = 465.0f; //420 
			Title_arrow_right = 620.0f;
		}
	}
	if (Paladin)
	{
		if (Title_arrow_fixsizeX < 0)
		{
			Title_arrow_fixsizeX = 15;
			Title_arrow_fixsizeX_right = 15;
			Title_arrow_left = 640.0f; //420 
			Title_arrow_right = 795.0f;
		}
	}
	if (Bottler)
	{
		if (Title_arrow_fixsizeX < 0)
		{
			Title_arrow_fixsizeX = 15;
			Title_arrow_fixsizeX_right = 15;
			Title_arrow_left = 95.0f; //420 
			Title_arrow_right = 250.0f;
		}
	}
	if (Peasant)
	{
		if (Title_arrow_fixsizeX < 0)
		{
			Title_arrow_fixsizeX = 15;
			Title_arrow_fixsizeX_right = 15;
			Title_arrow_left = 285.0f; //420 
			Title_arrow_right = 440.0f;
		}
	}
	if (Random)
	{
		if (Title_arrow_fixsizeX < 0)
		{
			Title_arrow_fixsizeX = 15;
			Title_arrow_fixsizeX_right = 15;
			Title_arrow_left = 465.0f; //420 
			Title_arrow_right = 620.0f;
		}
	}
	if (Back)
	{
		if (Title_arrow_fixsizeX < 0)
		{
			Title_arrow_fixsizeX = 15;
			Title_arrow_fixsizeX_right = 15;
			Title_arrow_left = 640.0f; //420 
			Title_arrow_right = 795.0f;
		}
	}
}

void Title::Movearrow ()
{
	Title_arrow_fixsizeX -= 1;
	Title_arrow_left -= 1.5f;
	Title_arrow_right += 2.5f;
	Title_arrow_fixsizeX_right -= 1;
}

void Title::Textmove ()
{
	// 글자 흔들자  차차차
	for (viText = vText.begin (); viText != vText.end (); ++viText)
	{
		if (Start && ( viText < vText.begin () + 5 ))
		{
			if (abs ( Texttimer ) % 4 == 0 && Texttimer>0)
			{
				( *viText ).Y += 1.0f;
			}
			else if (abs ( Texttimer ) % 4 == 1 && Texttimer < 0)
			{
				( *viText ).Y -= 1.0f;
			}
		}
		else if (Options && ( viText > vText.begin () + 4 ) && ( viText < vText.begin () + 12 ))
		{
			if (abs ( Texttimer ) % 4 == 0 && Texttimer>0)
			{
				( *viText ).Y += 1.0f;
			}
			else if (abs ( Texttimer ) % 4 == 1 && Texttimer < 0)
			{
				( *viText ).Y -= 1.0f;
			}
		}
		else
		{
			( *viText ).X = ( *viText ).SaveX;
			( *viText ).Y = ( *viText ).SaveY;
		}
	}
	Texttimer--;
}

void Title::Cloudmove ()
{
	for (int i = 0; i < vtitle_All.size (); i++)
	{
		for (int j = 0; j < vtitle_All[i].size (); j++)
		{
			if (i == 1)
			{
				if (vtitle_All[i][j].X < -256)
				{
					savei = i;
					savej = j;
				}
				if (vtitle_All[i][j].X > 1024) vtitle_All[i][j].X = vtitle_All[savei][savej].X - 256;
				vtitle_All[i][j].X += 0.1f;
			}
			else if (i == 4)
			{
				if (vtitle_All[i][j].X <= -212)
				{
					savei4 = i;
					savej4 = j;
				}
				if (vtitle_All[i][j].X >= 300)  vtitle_All[i][j].X = vtitle_All[savei4][savej4].X - 256;
				vtitle_All[i][j].X += 0.2f;
			}
			else if (i == 5)
			{
				if (vtitle_All[i][j].X <= 512)
				{
					savei5 = i;
					savej5 = j;
				}
				if (vtitle_All[i][j].X >= 1024)
				{
					vtitle_All[i][j].X = vtitle_All[savei5][savej5].X - 256;
				}
				vtitle_All[i][j].X += 0.2f;
			}
			else if (i == 7)
			{
				if (vtitle_All[i][j].X > 1073)  vtitle_All[i][j].X = -462;
				vtitle_All[i][j].X += 0.3f;
			}
		}
	}
}

void Title::Keyinput ()
{
	if (KEYMANAGER->isOnceKeyDown ( VK_UP ))
	{
		SOUNDMANAGER->play ( "타이틀스왑소리", 1.0f );
		if (NowStart)
		{
			if (Bottler)
			{
				King = true;
				Kingonestart = true;
				Bottler = false;
				return;
			}
			if (Peasant)
			{
				Lancer = true;
				Lanceronestart = true;
				Peasant = false;
				return;
			}
			if (Random)
			{
				Shepherd = true;
				Shepherdonestart = true;
				Random = false;
				return;
			}
			if (Back)
			{
				Paladin = true;
				Paladinonestart = true;
				Back = false;
				return;
			}
		}
	}
	if (KEYMANAGER->isOnceKeyDown ( VK_DOWN ))
	{
		SOUNDMANAGER->play ( "타이틀스왑소리", 1.0f );
		if (NowStart)
		{
			if (King)
			{
				Bottler = true;
				Bottleronestart = true;
				King = false;
				return;
			}
			if (Lancer)
			{
				Peasant = true;
				Peasantonestart = true;
				Lancer = false;
				return;
			}
			if (Shepherd)
			{
				Random = true;
				Randomonestart = true;
				Shepherd = false;
				return;
			}
			if (Paladin)
			{
				Back = true;
				Backonestart = true;
				Paladin = false;
				return;
			}
		}
	}
	if (KEYMANAGER->isOnceKeyDown ( VK_RIGHT ))
	{
		SOUNDMANAGER->play ( "타이틀스왑소리", 1.0f );
		if (!NowStart)
		{
			if (Options)
			{
				Exit = true;
				Exitonestart = true;
				Options = false;
				return;
			}
			if (Start)
			{
				Options = true;
				Optionsonestart = true;
				Start = false;
				return;
			}
			if (Exit)
			{
				Start = true;
				Startonestart = true;
				Exit = false;
				return;
			}
		}

		else
		{
			if (King)
			{
				Lancer = true;
				Lanceronestart = true;
				King = false;
				return;
			}
			if (Lancer)
			{
				Shepherd = true;
				Shepherdonestart = true;
				Lancer = false;
				return;
			}
			if (Shepherd)
			{
				Paladin = true;
				Paladinonestart = true;
				Shepherd = false;
				return;
			}
			if (Paladin)
			{
				King = true;
				Kingonestart = true;
				Paladin = false;
				return;
			}
			if (Bottler)
			{
				Peasant = true;
				Peasantonestart = true;
				Bottler = false;
				return;
			}
			if (Peasant)
			{
				Random = true;
				Randomonestart = true;
				Peasant = false;
				return;
			}
			if (Random)
			{
				Back = true;
				Backonestart = true;
				Random = false;
				return;
			}
			if (Back)
			{
				Bottler = true;
				Bottleronestart = true;
				Back = false;
				return;
			}
		}

	}

	if (KEYMANAGER->isOnceKeyDown ( VK_LEFT ))
	{
		SOUNDMANAGER->play ( "타이틀스왑소리", 1.0f );
		if (!NowStart)
		{
			if (Options)
			{
				Start = true;
				Startonestart = true;
				Options = false;
				return;
			}
			if (Exit)
			{
				Options = true;
				Optionsonestart = true;
				Exit = false;
				return;
			}
			if (Start)
			{
				Exit = true;
				Exitonestart = true;
				Start = false;
				return;
			}
		}
		else
		{
			if (Lancer)
			{
				Lancer = false;
				King = true;
				Kingonestart = true;
				return;
			}
			if (Shepherd)
			{
				Lancer = true;
				Lanceronestart = true;
				Shepherd = false;
				return;
			}
			if (Paladin)
			{
				Shepherd = true;
				Shepherdonestart = true;
				Paladin = false;
				return;
			}
			if (King)
			{
				Paladin = true;
				Paladinonestart = true;
				King = false;
				return;
			}
			if (Bottler)
			{
				Back = true;
				Backonestart = true;
				Bottler = false;
				return;
			}
			if (Peasant)
			{
				Bottler = true;
				Bottleronestart = true;
				Peasant = false;
				return;
			}
			if (Random)
			{
				Peasant = true;
				Peasantonestart = true;
				Random = false;
				return;
			}
			if (Back)
			{
				Random = true;
				Randomonestart = true;
				Back = false;
				return;
			}
		}
	}

	if (KEYMANAGER->isOnceKeyDown ( VK_SPACE ))
	{
		if (Start)
		{
			StartClick = true;
			Start = false;
			Alpha = 1.0f;
			StartAlpha = 0.0f;
			Is_AlphaPlus = false;
			SOUNDMANAGER->play ( "타이틀메뉴소리", 1.0f );
		}
		if (NowStart)
		{
			if (King)
			{
				King = false;
				CharacterSelect =KING;
				SOUNDMANAGER->play ( "타이틀메뉴소리", 1.0f );
				SOUNDMANAGER->stop ( "타이틀배경" );
				SCENEMANAGER->ChangeScene ( "메인게임" );
			}
			if (Lancer)
			{
				Lancer = false;
				CharacterSelect = LANCER;
				SOUNDMANAGER->play ( "타이틀메뉴소리", 1.0f );
				SOUNDMANAGER->stop ( "타이틀배경" );
				SCENEMANAGER->ChangeScene ( "메인게임" );
			}
			if (Shepherd)
			{
				Shepherd = false;
				CharacterSelect = SHEPHERD;
				SOUNDMANAGER->play ( "타이틀메뉴소리", 1.0f );
				SOUNDMANAGER->stop ( "타이틀배경" );
				SCENEMANAGER->ChangeScene ( "메인게임" );
			}
			if (Paladin)
			{
				Paladin = false;
				CharacterSelect = PALADIN;
				SOUNDMANAGER->play ( "타이틀메뉴소리", 1.0f );
				SOUNDMANAGER->stop ( "타이틀배경" );
				SCENEMANAGER->ChangeScene ( "메인게임" );
			}
			if (Bottler)
			{
				Bottler = false;
				CharacterSelect = BOTTLER;
				SOUNDMANAGER->play ( "타이틀메뉴소리", 1.0f );
				SOUNDMANAGER->stop ( "타이틀배경" );
				SCENEMANAGER->ChangeScene ( "메인게임" );
			}
			if (Peasant)
			{
				Peasant = false;
				CharacterSelect = PEASANT;
				SOUNDMANAGER->play ( "타이틀메뉴소리", 1.0f );
				SOUNDMANAGER->stop ( "타이틀배경" );
				SCENEMANAGER->ChangeScene ( "메인게임" );
			}
			if (Random)
			{
				Random = false;
				CharacterSelect = RND->getInt (7 );
				SOUNDMANAGER->play ( "타이틀메뉴소리", 1.0f );
				SOUNDMANAGER->stop ( "타이틀배경" );
				SCENEMANAGER->ChangeScene ( "메인게임" );
			}
			if (Back)
			{
				StartAlpha = 1.0f;
				Alpha = 0.0f;
				BackClick = true;
				Back = false;
				Is_StartAlphaPlus = false;
				SOUNDMANAGER->play ( "타이틀메뉴소리", 1.0f );
			}
		}



	}
}

void Title::_StartClick ()
{
	if (StartClick)
	{
		for (int i = 0; i < vtitle_All.size (); i++)
		{

			for (int j = 0; j < vtitle_All[i].size (); j++)
			{

				if (i >= 8 && i<11)
				{
					if (MapSpeed > 7.0f) MapSpeed = 7.0f;
					vtitle_All[i][j].X += MapSpeed;
					if (MapSpeed < 7.0f) MapSpeed += 0.3f;

				}
				if (i == 0) vtitle_All[i][j].X += 0.6f;
				else if (i == 1) vtitle_All[i][j].X += 0.6f;
				else if (i == 2) vtitle_All[i][j].X += 0.8f;
				else if (i == 3) vtitle_All[i][j].X += 1.5f;
				else if (i == 4) vtitle_All[i][j].X += 1.0f;
				else if (i == 5) vtitle_All[i][j].X += 1.0f;
				else if (i == 6) vtitle_All[i][j].X += 3.0f;
				else if (i == 7) vtitle_All[i][j].X += MapSpeed;
				if (vtitle_All[10][0].X >= 970)
				{
					StartClick = false;
					NowStart = true;
					King = true;
					Kingonestart = true;
					Is_StartAlphaPlus = true;
					NowMenu = false;
				}
			}


		}
	}
}

void Title::_BackClick ()
{
	if (BackClick)
	{
		for (int i = 0; i < vtitle_All.size (); i++)
		{

			for (int j = 0; j < vtitle_All[i].size (); j++)
			{

				if (i >= 8 && i<11)
				{
					if (MapSpeed > 7.0f) MapSpeed = 7.0f;
					vtitle_All[i][j].X -= MapSpeed;
					if (MapSpeed < 7.0f) MapSpeed += 0.3f;

				}
				if (i == 0) vtitle_All[i][j].X -= 0.6f;
				else if (i == 1) vtitle_All[i][j].X -= 0.6f;
				else if (i == 2) vtitle_All[i][j].X -= 0.8f;
				else if (i == 3) vtitle_All[i][j].X -= 1.5f;
				else if (i == 4) vtitle_All[i][j].X -= 1.0f;
				else if (i == 5) vtitle_All[i][j].X -= 1.0f;
				else if (i == 6) vtitle_All[i][j].X -= 3.0f;
				else if (i == 7) vtitle_All[i][j].X -= MapSpeed;
				if (vtitle_All[10][0].X <= 530) //530 인데 
				{
					BackClick = false;
					Start = true;
					Startonestart = true;
					NowStart = false;
					NowMenu = true;
					Is_AlphaPlus = true;
				}
			}


		}
	}

}

void Title::Pushback_Text ( float X, float Y, int frameX, int frameY )
{
	SetTEXT.X = X;
	SetTEXT.Y = Y;
	SetTEXT.SaveX = X;
	SetTEXT.SaveY = Y;
	SetTEXT.Setframe_X = frameX;
	SetTEXT.Setframe_Y = frameY;
	vStartText.push_back ( SetTEXT );
}

void Title::Renderchar ( bool character, int SetframeX )
{
	if (character)
	{
		SPRITEMANAGER->FindSprite ( "character" )->SetFrameX ( SetframeX );
		SPRITEMANAGER->FindSprite ( "character" )->Stop ();
		SPRITEMANAGER->FindSprite ( "character" )->Render ( Character_X, Character_Y );
	}

}

